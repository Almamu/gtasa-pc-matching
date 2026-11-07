"""Reads COFF objects, and readies what cl compiled for a linker script to place function by function."""
import os
import struct

HEADER_SIZE = 20
SECTION_SIZE = 40
SYMBOL_SIZE = 18
RELOCATION_SIZE = 10
LNK_COMDAT = 0x1000
UNINITIALIZED = 0x80
EXECUTE = 0x20000000
WRITE = 0x80000000
ALIGNMENT = 0x00f00000
ALIGN_1 = 0x00100000
EXTERNAL = 2
STATIC = 3
ASSOCIATIVE = 5
FUNCTION_TYPE = 0x20
# what a compiled object has that isn't placed: data, tables and the functions nobody asked for are the asm's for now
UNPLACED = (".text", ".rdata", ".data", ".bss", ".xdata$x", ".text$x", ".drectve", ".CRT$XCU", ".text$yc", ".text$yd")
UNUSED = ".unused"
TABLE = ".xdata$x"
FUNCLETS = ".text$x"
NOP = b"\x90"
# of a section header: its data, relocations and line numbers
FILE_POINTERS = (20, 24, 28)


class Object:
    def __init__(self, path):
        self.stem = os.path.basename(path).split(".")[0]
        with open(path, "rb") as f:
            self.data = bytearray(f.read())
        data = self.data
        self.count, _, self.table, self.symbol_count = struct.unpack_from("<HIII", data, 2)
        self.strings = self.table + self.symbol_count * SYMBOL_SIZE
        self.extra = bytearray()
        self.sections = []
        for i in range(self.count):
            offset = HEADER_SIZE + i * SECTION_SIZE
            size, raw, relocations, _, number, _, flags = struct.unpack_from("<4xIIIIHHI", data, offset + 12)
            self.sections.append({
                "name": self.name_at(offset), "flags": flags, "header": offset,
                "data": bytes(size) if flags & UNINITIALIZED else bytes(data[raw : raw + size]),
                "relocations": [struct.unpack_from("<IIH", data, relocations + j * RELOCATION_SIZE) for j in range(number)],
                "parent": None,
            })
        self.symbols = {}
        i = 0
        while i < self.symbol_count:
            offset = self.table + i * SYMBOL_SIZE
            value, section, kind, storage, aux = struct.unpack_from("<IhHBB", data, offset + 8)
            name = self.name_at(offset)
            self.symbols[i] = {"name": name, "section": section, "value": value, "storage": storage, "type": kind}
            if storage == STATIC and aux and name == self.sections[section - 1]["name"]:
                number, selection = struct.unpack_from("<HB", data, offset + SYMBOL_SIZE + 12)
                if selection == ASSOCIATIVE:
                    self.sections[section - 1]["parent"] = number - 1
            i += 1 + aux

    def local_name(self, name):
        """The name a static variable goes by once it has to be reachable from outside its object."""
        return f"__local_{self.stem}_{name}"

    def extent(self, section, value):
        """Where what starts at an offset of a section ends, going by the symbols in it."""
        size = len(self.sections[section]["data"])
        after = [s["value"] for s in self.symbols.values() if s["section"] == section + 1 and s["value"] > value]
        return min(after + [size])

    def name_at(self, offset):
        raw = bytes(self.data[offset : offset + 8])
        if raw[:4] == b"\0\0\0\0":
            start = self.strings + struct.unpack("<I", raw[4:8])[0]
            return self.data[start : self.data.index(b"\0", start)].decode()
        return raw.rstrip(b"\0").decode()

    def functions(self):
        """Function symbols defined here, as {name: section index}."""
        return {
            s["name"]: s["section"] - 1 for s in self.symbols.values()
            if s["section"] > 0 and s["storage"] in (EXTERNAL, STATIC) and s["type"] & FUNCTION_TYPE
            and self.sections[s["section"] - 1]["flags"] & EXECUTE
        }

    def funclets(self, section):
        """The funclets section of the function in a section, or None."""
        for i, candidate in enumerate(self.sections):
            if candidate["name"] == FUNCLETS and candidate["parent"] == section:
                return i
        return None

    def code_size(self, section):
        """How much of a section is code, as cl pads them to 16 bytes with nops, whatever the original was padded with."""
        data = self.sections[section]["data"]
        return max([len(data.rstrip(NOP))] + [offset + 4 for offset, _, _ in self.sections[section]["relocations"]])

    def trim(self, section):
        """Leaves a section with just its code, starting wherever it's put, so that the script can do the padding."""
        header = self.sections[section]["header"]
        struct.pack_into("<I", self.data, header + 16, self.code_size(section))
        flags = struct.unpack_from("<I", self.data, header + 36)[0] & ~ALIGNMENT | ALIGN_1
        struct.pack_into("<I", self.data, header + 36, flags)

    def rename(self, section, name):
        """Renames a section, which stops being a COMDAT, as the script says where it goes and that it's kept."""
        header = self.sections[section]["header"]
        self.data[header : header + 8] = name.encode().ljust(8, b"\0")
        flags = struct.unpack_from("<I", self.data, header + 36)[0] & ~LNK_COMDAT
        struct.pack_into("<I", self.data, header + 36, flags)

    def externalise(self, index, name):
        """Makes a symbol an undefined external one, so what's in the asm stands in for what it was."""
        offset = self.table + index * SYMBOL_SIZE
        length = struct.unpack_from("<I", self.data, self.strings)[0]
        self.data[offset : offset + 8] = b"\0\0\0\0" + struct.pack("<I", length + len(self.extra))
        struct.pack_into("<IhHBB", self.data, offset + 8, 0, 0, 0, EXTERNAL, 0)
        self.extra += name.encode() + b"\0"
        self.symbols[index].update(name=name, section=0, storage=EXTERNAL)

    def localise(self, index):
        """Makes a symbol this object's own, so that others defining the same name don't clash with it."""
        struct.pack_into("<B", self.data, self.table + index * SYMBOL_SIZE + 16, STATIC)
        self.symbols[index]["storage"] = STATIC

    def save(self, path):
        length = struct.unpack_from("<I", self.data, self.strings)[0]
        end = self.strings + length
        # cl can leave sections after the string table, which only has room to grow at its end
        for section in self.sections:
            for field in FILE_POINTERS:
                pointer = struct.unpack_from("<I", self.data, section["header"] + field)[0]
                if pointer >= end:
                    struct.pack_into("<I", self.data, section["header"] + field, pointer + len(self.extra))
        struct.pack_into("<I", self.data, self.strings, length + len(self.extra))
        with open(path, "wb") as f:
            f.write(self.data[:end] + self.extra + self.data[end:])
