#!/usr/bin/env python3
"""Writes the IDE projects in ide/ from the repository's file list (ide/README.md, #3740).

usage: gen-ide.py [--check]

Every file of src/ git tracks goes in the projects, in filters that follow its folders, so that the IDE can browse and
search them. Only VS.NET 2002's solution compiles anything itself; the others are NMake (Makefile) projects whose
Build, Rebuild and Clean run ide/ide.cmd, which runs tools/ide.py. All have the configurations the user chose on
2026-11-30, Compact, NormalMatching and NormalX32 (tools/ide.py says what each builds). The NMake projects have
Modern and ModernOpt too (#4713): the clang-built exe of tools/modern.py --link (and --link --opt), with LLVM's
installer in place of an old Visual Studio, and its PDB for the IDE's debugger. VS.NET 2002's solution hasn't them:
it's the original's toolchain, and whether its debugger reads lld-link's PDB (a newer format's) is untried.

- ide/vs2005/: gtasa.sln and gtasa.vcproj, Visual Studio 2005's formats (solution 9.00, project 8.00);
- ide/vs2010/: gtasa.sln, gtasa.vcxproj and its .filters, Visual Studio 2010's (solution 11.00, ToolsVersion 4.0);
- ide/vs2025/: the same for Visual Studio 2012 and later, 2022 and 2026 among them (solution 12.00, no ToolsVersion,
  the installed Visual Studio's own platform toolset, which an NMake project only needs to load);
- ide/vs2002/: VS.NET 2002's native solution (#3739), formats 7.00 as its installer's samples and wizards have them:
  gtasa.sln, game.vcproj (a static library VS.NET 2002's cl 13 compiles with build.py's flags and precompiled
  header, made by event.cpp for C++ and by precompiled_c.c, which it writes too, for C), renderware.vcproj (a Utility project, VC6
  from deps/ as a custom build step per file) and gtasa.vcproj, which links their objects with LINK 7.0 by link7.py:
  NormalX32's, and in CompactLink7 and NormalMatchingLink7 the matching link and postlink.py's passes as its custom
  build and post-build steps. Compact and NormalMatching are build.py's builds until build.LINK7_BY_DEFAULT is True,
  and CompactLink7 and NormalMatchingLink7 are Compact and NormalMatching then (#3736): the solution's configurations
  follow that constant, and it's written again when it changes.

Run it again whenever a file of src/ is added, removed or renamed, and commit what changes. --check writes nothing and
exits 1 if any of them isn't what it would write. The output only depends on the file list and
build.LINK7_BY_DEFAULT, as the GUIDs are made from fixed names, so it's the same on any machine.
"""
import os
import subprocess
import sys
import uuid
from xml.sax.saxutils import escape

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IDE = os.path.join(ROOT, "ide")
NAME = "gtasa"
# Compact: the SecuROM-matching build, its only configuration. NormalMatching: the build with no SecuROM pass, held to
# its own sha256. NormalX32: the non-matching build (everything in src/, free layout, 32-bit), which was NonMatching.
# Normal's x64, a 64-bit build with a modern compiler, is for later and has no configuration yet (#4421)
# Modern and ModernOpt: the clang-built exe (modern.py --link, -O0 and -O2; #4713), in the NMake projects only
CONFIGURATIONS = ["Compact", "NormalMatching", "NormalX32", "Modern", "ModernOpt"]
# what each configuration's build gives, to debug, relative to the repository
OUTPUTS = {"Compact": r"build\gta_sa.exe", "NormalMatching": r"build\gta_sa_normal.exe",
           "NormalX32": r"build\link7\gta_sa_nonmatching.exe", "Modern": r"build\modern\gta_sa.exe",
           "ModernOpt": r"build\modern-opt\gta_sa.exe"}
# for IntelliSense only: where build.py's cl finds headers (build.INCLUDES and vc7.env), and its forced include
INCLUDES = [r"src", r"deps\rw36\RW36\Graphics\rwsdk\include\d3d9", r"deps\oggvorbis-win32sdk-1.0.1\include",
            r"deps\vc7\INCLUDE", r"deps\vc7\PLATFORMSDK\Include", r"deps\dx90bsdk\sdk\Include"]
FORCED_INCLUDE = r"src\Game\precompiled.h"
DEFINES = {"Compact": ["WIN32", "_WINDOWS", "_MT"], "NormalMatching": ["WIN32", "_WINDOWS", "_MT"],
           "NormalX32": ["WIN32", "_WINDOWS", "_MT", "NONMATCHING"],
           "Modern": ["WIN32", "_WINDOWS", "_MT", "NONMATCHING", "GTASA_RENDER_SETS"],
           "ModernOpt": ["WIN32", "_WINDOWS", "_MT", "NONMATCHING", "GTASA_RENDER_SETS"]}
# where the debugger starts the game: the game's files, as tools/playtest.py has them
GAME = r"deps\game"
# a path of the repository from a project's file, two folders below the root (kept out of f-strings' braces, which
# can't have a backslash before Python 3.12)
BACKSLASH = "\\"
UP = "..\\..\\"
VC_PROJECT = "{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}"
SOURCE = (".c", ".cpp")
HEADER = (".h", ".inl")
# the shim the projects call, which finds a Python on Windows
SHIM = """@echo off
rem What the IDE projects run, see ide\\README.md: ide.cmd build, rebuild or clean, then Compact, NormalMatching,
rem NormalX32, Modern or ModernOpt.
rem It runs tools\\ide.py with GTASA_PYTHON if that is set, else with the py launcher, else with python from the PATH.
rem Written by tools\\gen-ide.py.
setlocal
set "GTASA_IDE_SCRIPT=%~dp0..\\tools\\ide.py"
if defined GTASA_PYTHON goto given
where py >nul 2>nul
if errorlevel 1 goto path
call py -3 "%GTASA_IDE_SCRIPT%" %*
exit /b %ERRORLEVEL%
:path
call python "%GTASA_IDE_SCRIPT%" %*
exit /b %ERRORLEVEL%
:given
call "%GTASA_PYTHON%" "%GTASA_IDE_SCRIPT%" %*
exit /b %ERRORLEVEL%
"""


def guid(name):
    return "{" + str(uuid.uuid5(uuid.NAMESPACE_URL, f"https://github.com/Almamu/gtasa-pc-matching/{name}")).upper() + "}"


def files():
    """src/'s files as git has them, else as they are on disk, with backslashes."""
    try:
        listed = subprocess.run(["git", "ls-files", "-z", "src"], cwd=ROOT, capture_output=True, check=True).stdout
        paths = [path.decode() for path in listed.split(b"\0") if path]
    except (OSError, subprocess.CalledProcessError):
        paths = [os.path.relpath(os.path.join(folder, name), ROOT).replace(os.sep, "/")
                 for folder, _, names in os.walk(os.path.join(ROOT, "src")) for name in names]
    return sorted((path.replace("/", "\\") for path in paths), key=lambda path: (path.lower(), path))


def attr(value):
    """An attribute's value in double quotes, as Visual Studio writes them."""
    return '"' + escape(value, {'"': "&quot;"}) + '"'


# the project file's folder, with its backslash: Visual Studio 2005's macro, which the .vcxproj projects have as
# MSBuild's reserved property instead (vcxproj)
PROJECT_DIR = "$(ProjectDir)"
MSBUILD_PROJECT_DIR = "$(MSBuildProjectDirectory)\\"


def from_project(path):
    """A path of the repository as the projects give it: from their folder, two below the root."""
    return PROJECT_DIR + UP + path


def command(action, configuration):
    """What Build, Rebuild and Clean run: Visual Studio runs it with cmd.exe, in a batch file of its own."""
    return f'call "{PROJECT_DIR}..\\ide.cmd" {action} {configuration}'


def solution(version, project, project_guid):
    """A solution of the one project. version: (format, the comment line, and the lines after it)."""
    form, comment, extra = version
    lines = ["", f"Microsoft Visual Studio Solution File, Format Version {form}", comment, *extra,
             f'Project("{VC_PROJECT}") = "{NAME}", "{project}", "{project_guid}"', "EndProject", "Global",
             "\tGlobalSection(SolutionConfigurationPlatforms) = preSolution"]
    lines += [f"\t\t{c}|Win32 = {c}|Win32" for c in CONFIGURATIONS]
    lines += ["\tEndGlobalSection", "\tGlobalSection(ProjectConfigurationPlatforms) = postSolution"]
    for c in CONFIGURATIONS:
        lines += [f"\t\t{project_guid}.{c}|Win32.ActiveCfg = {c}|Win32", f"\t\t{project_guid}.{c}|Win32.Build.0 = {c}|Win32"]
    lines += ["\tEndGlobalSection", "\tGlobalSection(SolutionProperties) = preSolution", "\t\tHideSolutionNode = FALSE",
              "\tEndGlobalSection", "EndGlobal", ""]
    return "﻿" + "\r\n".join(lines)


def vcproj(paths):
    """Visual Studio 2005's project (format 8.00): a Makefile project is ConfigurationType 0 with a VCNMakeTool."""
    project_guid = guid("ide/vs2005/gtasa.vcproj")
    out = ['<?xml version="1.0" encoding="Windows-1252"?>', "<VisualStudioProject", '\tProjectType="Visual C++"',
           '\tVersion="8.00"', f'\tName="{NAME}"', f'\tProjectGUID="{project_guid}"', f'\tRootNamespace="{NAME}"',
           '\tKeyword="MakeFileProj"', "\t>", "\t<Platforms>", "\t\t<Platform", '\t\t\tName="Win32"', "\t\t/>",
           "\t</Platforms>", "\t<ToolFiles>", "\t</ToolFiles>", "\t<Configurations>"]
    for c in CONFIGURATIONS:
        tool = {
            "Name": "VCNMakeTool",
            "BuildCommandLine": command("build", c),
            "ReBuildCommandLine": command("rebuild", c),
            "CleanCommandLine": command("clean", c),
            "Output": from_project(OUTPUTS[c]),
            "PreprocessorDefinitions": ";".join(DEFINES[c]),
            "IncludeSearchPath": ";".join(from_project(path) for path in INCLUDES),
            "ForcedIncludes": from_project(FORCED_INCLUDE),
            "AssemblySearchPath": "",
            "ForcedUsingAssemblies": "",
            "CompileAsManaged": "",
        }
        out += ["\t\t<Configuration", f'\t\t\tName="{c}|Win32"', f"\t\t\tOutputDirectory={attr(from_project('build'))}",
                "\t\t\tIntermediateDirectory=" + attr(from_project("build\\ide\\vs2005\\$(ConfigurationName)")),
                '\t\t\tConfigurationType="0"', "\t\t\t>", "\t\t\t<Tool"]
        out += [f"\t\t\t\t{key}={attr(value)}" for key, value in tool.items()]
        out += ["\t\t\t/>", "\t\t</Configuration>"]
    out += ["\t</Configurations>", "\t<References>", "\t</References>", "\t<Files>"]

    def folder(prefix, depth, items):
        # items: paths below prefix, as lists of their parts
        here = [parts for parts in items if len(parts) == 1]
        below = {}
        for parts in items:
            if len(parts) > 1:
                below.setdefault(parts[0], []).append(parts[1:])
        tabs = "\t" * depth
        for name in sorted(below, key=lambda name: (name.lower(), name)):
            out.extend([f"{tabs}<Filter", f"{tabs}\tName={attr(name)}", f"{tabs}\t>"])
            folder(prefix + name + "\\", depth + 1, below[name])
            out.append(f"{tabs}</Filter>")
        for parts in here:
            out.extend([f"{tabs}<File", f"{tabs}\tRelativePath={attr(UP + prefix + parts[0])}",
                        f"{tabs}\t>", f"{tabs}</File>"])

    folder("", 2, [path.split("\\") for path in paths])
    out += ["\t</Files>", "\t<Globals>", "\t</Globals>", "</VisualStudioProject>", ""]
    return "\r\n".join(out), project_guid


def item_kind(path):
    lower = path.lower()
    if lower.endswith(SOURCE):
        return "ClCompile"
    if lower.endswith(HEADER):
        return "ClInclude"
    return "None"


def vcxproj(paths, folder_name, tools_version):
    """Visual Studio 2010's and later's project: ConfigurationType Makefile, with its NMake properties."""
    project_guid = guid(f"ide/{folder_name}/gtasa.vcxproj")
    version = f' ToolsVersion="{tools_version}"' if tools_version else ""
    out = ['<?xml version="1.0" encoding="utf-8"?>',
           f'<Project DefaultTargets="Build"{version} xmlns="http://schemas.microsoft.com/developer/msbuild/2003">',
           '  <ItemGroup Label="ProjectConfigurations">']
    for c in CONFIGURATIONS:
        out += [f'    <ProjectConfiguration Include="{c}|Win32">', f"      <Configuration>{c}</Configuration>",
                "      <Platform>Win32</Platform>", "    </ProjectConfiguration>"]
    out += ["  </ItemGroup>", '  <PropertyGroup Label="Globals">', f"    <ProjectGuid>{project_guid}</ProjectGuid>",
            f"    <RootNamespace>{NAME}</RootNamespace>", "    <Keyword>MakeFileProj</Keyword>", "  </PropertyGroup>",
            '  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.Default.props" />']
    for c in CONFIGURATIONS:
        out += [f"  <PropertyGroup Condition=\"'$(Configuration)|$(Platform)'=='{c}|Win32'\" Label=\"Configuration\">",
                "    <ConfigurationType>Makefile</ConfigurationType>", "    <UseDebugLibraries>false</UseDebugLibraries>"]
        if not tools_version:
            # whatever Visual Studio opens it: an NMake project uses none of the toolset's compilers
            out.append("    <PlatformToolset>$(DefaultPlatformToolset)</PlatformToolset>")
        out.append("  </PropertyGroup>")
    out += ['  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.props" />', '  <ImportGroup Label="ExtensionSettings">',
            "  </ImportGroup>", '  <PropertyGroup Label="UserMacros" />']
    includes = ";".join(from_project(path) for path in INCLUDES)
    for c in CONFIGURATIONS:
        properties = [
            ("OutDir", from_project("build\\")),
            ("IntDir", from_project(f"build\\ide\\{folder_name}\\$(Configuration)\\")),
            ("NMakeBuildCommandLine", command("build", c)),
            ("NMakeReBuildCommandLine", command("rebuild", c)),
            ("NMakeCleanCommandLine", command("clean", c)),
            ("NMakeOutput", from_project(OUTPUTS[c])),
            ("NMakePreprocessorDefinitions", ";".join(DEFINES[c])),
            ("NMakeIncludeSearchPath", includes),
            ("NMakeForcedIncludes", from_project(FORCED_INCLUDE)),
            # IntelliSense's system headers: VS.NET 2002's and the SDKs' from deps/, not the installed Visual Studio's
            ("IncludePath", includes),
            ("LocalDebuggerCommand", from_project(OUTPUTS[c])),
            ("LocalDebuggerWorkingDirectory", from_project(GAME)),
            ("DebuggerFlavor", "WindowsLocalDebugger"),
        ]
        out.append(f"  <PropertyGroup Condition=\"'$(Configuration)|$(Platform)'=='{c}|Win32'\">")
        out += [f"    <{key}>{escape(value)}</{key}>" for key, value in properties]
        out.append("  </PropertyGroup>")
    by_kind = {}
    for path in paths:
        by_kind.setdefault(item_kind(path), []).append(path)
    for kind in ("ClCompile", "ClInclude", "None"):
        if kind in by_kind:
            out.append("  <ItemGroup>")
            out += [f"    <{kind} Include={attr(UP + path)} />" for path in by_kind[kind]]
            out.append("  </ItemGroup>")
    out += ['  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.targets" />', '  <ImportGroup Label="ExtensionTargets">',
            "  </ImportGroup>", "</Project>", ""]
    # MSBuild always has its reserved property, where $(ProjectDir) is one of the C++ targets'
    return "\r\n".join(out).replace(PROJECT_DIR, MSBUILD_PROJECT_DIR), project_guid


def filters(paths, folder_name):
    """The .vcxproj.filters: a filter per folder, each file in its folder's."""
    folders = set()
    for path in paths:
        parts = path.split("\\")[:-1]
        for i in range(1, len(parts) + 1):
            folders.add("\\".join(parts[:i]))
    out = ['<?xml version="1.0" encoding="utf-8"?>',
           '<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">', "  <ItemGroup>"]
    for name in sorted(folders, key=lambda name: (name.lower(), name)):
        out += [f"    <Filter Include={attr(name)}>",
                f"      <UniqueIdentifier>{guid(f'ide/{folder_name}/filter/{name}')}</UniqueIdentifier>", "    </Filter>"]
    out.append("  </ItemGroup>")
    by_kind = {}
    for path in paths:
        by_kind.setdefault(item_kind(path), []).append(path)
    for kind in ("ClCompile", "ClInclude", "None"):
        if kind in by_kind:
            out.append("  <ItemGroup>")
            for path in by_kind[kind]:
                out += [f"    <{kind} Include={attr(UP + path)}>",
                        f"      <Filter>{escape(path.rsplit(BACKSLASH, 1)[0])}</Filter>", f"    </{kind}>"]
            out.append("  </ItemGroup>")
    out += ["</Project>", ""]
    return "\r\n".join(out)

# VS.NET 2002's native solution (ide/vs2002/, #3739): formats 7.00, as its own samples and wizards in deps/vsnet2002's
# installer write them (no byte-order mark, `encoding = "Windows-1252"`, an element's `>` or `/>` on its last
# attribute's line, ConfigName.N and ProjectDependencies in the solution)
VS2002 = "vs2002"
# where VS.NET 2002's compiles go, below build/: an object per file, by the file's name in game/ (cl's default,
# $(IntDir)/$(InputName).obj: no two game files share a name) and by build.py's stem in renderware/ (two stdkey.c).
# game's and renderware's configurations are these two: Compact and NormalMatching compile src/ the same way, as
# Matching
VS2002_OUTPUTS = {"Matching": r"build\ide\vs2002\Matching", "NonMatching": r"build\ide\vs2002\NonMatching"}
# the solution's configurations that are VS.NET 2002's matching builds (#3739), by the configuration they build:
# game and renderware compiled without NONMATCHING, as build.py's matching build compiles them, LINK 7.0's link of
# their objects as link7.py --matching links build.py's (ide.py link: link7.py --matching --compiled), and
# postlink.py's passes as the post-build step (ide.py postlink: link7.py --matching --compiled --only-passes, with
# --compact for Compact). They're Compact and NormalMatching once build.py links with LINK 7.0 (build.LINK7_BY_DEFAULT,
# #3736); until then Compact and NormalMatching are build.py's builds with GNU ld, as in the NMake projects, and these
# are configurations of their own. The link isn't a VCLinkerTool: VS.NET 2002 gives LINK its options in a
# response file of its own, LINK 7.0 reads no response file named in another (LNK1181), and what LINK is given
# (asm/'s objects, the weak externals, in the original's order) changes as functions match, which a project file
# that only follows the file list can't have
NATIVE = {c: c if build.LINK7_BY_DEFAULT else c + "Link7" for c in ("Compact", "NormalMatching")}
NATIVE_BUILDS = {native: c for c, native in NATIVE.items()}
VS2002_CONFIGURATIONS = ["Compact", "NormalMatching", *(n for n in NATIVE.values() if n not in CONFIGURATIONS),
                         "NormalX32"]
# what the native post-build step says it makes
NATIVE_PASSES = {
    "Compact": r"postlink.py's passes: build\link7\gta_sa_original.exe, held to its sha256",
    "NormalMatching": r"postlink.py's passes: build\link7\gta_sa_original.exe and gta_sa_normal.exe, each held to its "
                      "sha256",
}
# what the native matching link's custom build step names as its output: nothing writes it, so that VS.NET 2002 runs
# the step at every build (LINK's inputs are more than the projects' objects: asm/, config/, the libraries)
ALWAYS_LINKS = r"$(IntDir)\links-every-build"
# the projects' folder from the root and back, for the settings VS.NET 2002 gives cl, which it runs in the project's
# folder
FROM_VS2002 = UP
# build.py's flags (CL_FLAGS, GAME_FLAGS, RENDERWARE_FLAGS) as the compiler tool's settings, and the headers build.py's
# cl reads, in its order: build.INCLUDES by /I, then vc7.env()'s INCLUDE, which /X (IgnoreStandardIncludePath) puts
# on the command line instead of the installed Visual Studio's directories, so the DirectX 9 SDK's stay last
VS2002_INCLUDES = [r"src", r"deps\rw36\RW36\Graphics\rwsdk\include\d3d9", r"deps\oggvorbis-win32sdk-1.0.1\include",
                   r"deps\vc7\INCLUDE", r"deps\vc7\PLATFORMSDK\Include", r"deps\dx90bsdk\sdk\Include"]
# the precompiled header as build.py makes it (pch_flags): /Yc with no name of a unit that stops at #pragma hdrstop
# right after the forced include, and /FI and /Yu of it in every other game file. C++'s unit is event.cpp, the game's
# "Create Precompiled Header" file (build.PCH_CREATOR); C's is one this writes (build.PCH_UNIT's), as a C file can't
# use C++'s
PCH_THROUGH = "Game/precompiled.h"
PCH_CREATOR = ("src\\Game\\win\\event.cpp", "gtasa.pch")
PCH_UNITS = {".c": ("precompiled_c.c", "gtasa_c.pch")}
# the second precompiled header, which holds no header, for build.EMPTY_PCH_UNITS (#3751): made from a unit this writes
# (build.PCH_UNIT's) with it force-included, and used by those files in place of PCH_THROUGH
EMPTY_PCH_THROUGH = "Game/precompiled_empty.h"
EMPTY_PCH_UNIT = ("precompiled_empty.cpp", "gtasa_empty.pch")
# the third, which holds only the maths headers, for build.MATHS_PCH_UNITS (#3751), made and used as the second is
MATHS_PCH_THROUGH = "Game/precompiled_maths.h"
MATHS_PCH_UNIT = ("precompiled_maths.cpp", "gtasa_maths.pch")
# the fourth, precompiled.h's headers with Timer.h after tag.h, for build.TLATE_PCH_UNITS (#3751), made and used as the
# second is
TLATE_PCH_THROUGH = "Game/precompiled_tlate.h"
TLATE_PCH_UNIT = ("precompiled_tlate.cpp", "gtasa_tlate.pch")
# the fifth, the maths headers and Placeable.h, for build.PLACEABLE_PCH_UNITS (#3751), made and used as the second is
PLACEABLE_PCH_THROUGH = "Game/precompiled_placeable.h"
PLACEABLE_PCH_UNIT = ("precompiled_placeable.cpp", "gtasa_placeable.pch")
# the sixth, the fourth's headers without the six its units parse themselves, for build.SHORT_PCH_UNITS (#3751), made
# and used as the second is
SHORT_PCH_THROUGH = "Game/precompiled_short.h"
SHORT_PCH_UNIT = ("precompiled_short.cpp", "gtasa_short.pch")
# the seventh, the sixth's headers without Renderer.h and with the maths headers first, for build.MFIRST_PCH_UNITS
# (#3751), made and used as the second is
MFIRST_PCH_THROUGH = "Game/precompiled_mfirst.h"
MFIRST_PCH_UNIT = ("precompiled_mfirst.cpp", "gtasa_mfirst.pch")
# the eighth, the sixth's headers without five more and with Vector2D.h and Timer.h after Vector.h, for
# build.VTIMER_PCH_UNITS (#3751), made and used as the second is
VTIMER_PCH_THROUGH = "Game/precompiled_vtimer.h"
VTIMER_PCH_UNIT = ("precompiled_vtimer.cpp", "gtasa_vtimer.pch")
# the ninth, the sixth's headers with the animation headers ahead of AnimManager.h, for build.ANIM_PCH_UNITS (#3751),
# made and used as the second is
ANIM_PCH_THROUGH = "Game/precompiled_anim.h"
ANIM_PCH_UNIT = ("precompiled_anim.cpp", "gtasa_anim.pch")
# the tenth, precompiled.h's headers with zones.h and the maths headers in streaming.obj's copy order, for
# build.STREAMING_PCH_UNITS (#4475), made and used as the second is
STREAMING_PCH_THROUGH = "Game/precompiled_streaming.h"
STREAMING_PCH_UNIT = ("precompiled_streaming.cpp", "gtasa_streaming.pch")
# the eleventh, the fourth's headers with Timer.h after matrix.h and shopping.h ahead of Streaming.h, for
# build.MTIMER_PCH_UNITS (#4475), made and used as the second is
MTIMER_PCH_THROUGH = "Game/precompiled_mtimer.h"
MTIMER_PCH_UNIT = ("precompiled_mtimer.cpp", "gtasa_mtimer.pch")
# TaskAttack.cpp's own, precompiled.h's headers and ColModel.h, Placeable.h and <vector>, for
# build.TASKATTACK_PCH_UNITS (#4475), made and used as the second is
TASKATTACK_PCH_THROUGH = "Game/precompiled_taskattack.h"
TASKATTACK_PCH_UNIT = ("precompiled_taskattack.cpp", "gtasa_taskattack.pch")
# Collision.cpp's own, the maths headers with Draw.h and Timer.h first and Vector2D.h last, then <new>, for
# build.COLLISION_PCH_UNITS (#4475), made and used as the second is
COLLISION_PCH_THROUGH = "Game/precompiled_collision.h"
COLLISION_PCH_UNIT = ("precompiled_collision.cpp", "gtasa_collision.pch")
# Building.cpp's own, precompiled.h's headers and Placeable.h and Pools.h, for build.BUILDING_PCH_UNITS (#4475), made
# and used as the second is
BUILDING_PCH_THROUGH = "Game/precompiled_building.h"
BUILDING_PCH_UNIT = ("precompiled_building.cpp", "gtasa_building.pch")
# script.cpp's own, the sixth's headers with Pad.h and Timer.h right after color.h, for build.SCRIPT_PCH_UNITS (#4475),
# made and used as the second is
SCRIPT_PCH_THROUGH = "Game/precompiled_script.h"
SCRIPT_PCH_UNIT = ("precompiled_script.cpp", "gtasa_script.pch")
# precompiled.h's headers with CustomPipelinesCommon.h before CustomCarEnvMapPipeline.h, for build.PIPES_PCH_UNITS
# (#4475), made and used as the second is
PIPES_PCH_THROUGH = "Game/precompiled_pipes.h"
PIPES_PCH_UNIT = ("precompiled_pipes.cpp", "gtasa_pipes.pch")
# entryexits.cpp's own, precompiled.h's headers without entryexits.h, ColStore.h and loadingscreen.h and with Vector2D.h
# ahead of matrix.h, for build.ENTRYEXITS_PCH_UNITS (#4475), made and used as the second is
ENTRYEXITS_PCH_THROUGH = "Game/precompiled_entryexits.h"
ENTRYEXITS_PCH_UNIT = ("precompiled_entryexits.cpp", "gtasa_entryexits.pch")
# 2dEffect.cpp's own, precompiled.h's headers and handy.h, for build.EFFECT2D_PCH_UNITS (#4399), made and used as the
# second is
EFFECT2D_PCH_THROUGH = "Game/precompiled_2deffect.h"
EFFECT2D_PCH_UNIT = ("precompiled_2deffect.cpp", "gtasa_2deffect.pch")
# ControllerConfig.cpp's own, precompiled.h's headers and AnimBlendAssociation.h, for build.CONTROLLERCONFIG_PCH_UNITS
# (#4405), made and used as the second is
CONTROLLERCONFIG_PCH_THROUGH = "Game/precompiled_controllerconfig.h"
CONTROLLERCONFIG_PCH_UNIT = ("precompiled_controllerconfig.cpp", "gtasa_controllerconfig.pch")
# TaskGoTo.cpp's own, precompiled.h's headers and pathfind.h, for build.TASKGOTO_PCH_UNITS (#4416), made and used as the
# second is
TASKGOTO_PCH_THROUGH = "Game/precompiled_taskgoto.h"
TASKGOTO_PCH_UNIT = ("precompiled_taskgoto.cpp", "gtasa_taskgoto.pch")
# Stats.cpp's own, precompiled.h's headers with menusystem.h after tag.h, for build.STATS_PCH_UNITS (#4425), made and
# used as the second is
STATS_PCH_THROUGH = "Game/precompiled_stats.h"
STATS_PCH_UNIT = ("precompiled_stats.cpp", "gtasa_stats.pch")
# taskallocator.cpp's own, precompiled.h's headers, some of the unit's, taskallocator.h and Pools.h, for
# build.TASKALLOCATOR_PCH_UNITS (#4426), made and used as the second is
TASKALLOCATOR_PCH_THROUGH = "Game/precompiled_taskallocator.h"
TASKALLOCATOR_PCH_UNIT = ("precompiled_taskallocator.cpp", "gtasa_taskallocator.pch")
# build.second_pch_header's file name: the header's through name and its unit
SECOND_PCHS = {os.path.basename(build.EMPTY_PCH_HEADER): (EMPTY_PCH_THROUGH, EMPTY_PCH_UNIT),
               os.path.basename(build.MATHS_PCH_HEADER): (MATHS_PCH_THROUGH, MATHS_PCH_UNIT),
               os.path.basename(build.TLATE_PCH_HEADER): (TLATE_PCH_THROUGH, TLATE_PCH_UNIT),
               os.path.basename(build.PLACEABLE_PCH_HEADER): (PLACEABLE_PCH_THROUGH, PLACEABLE_PCH_UNIT),
               os.path.basename(build.SHORT_PCH_HEADER): (SHORT_PCH_THROUGH, SHORT_PCH_UNIT),
               os.path.basename(build.MFIRST_PCH_HEADER): (MFIRST_PCH_THROUGH, MFIRST_PCH_UNIT),
               os.path.basename(build.VTIMER_PCH_HEADER): (VTIMER_PCH_THROUGH, VTIMER_PCH_UNIT),
               os.path.basename(build.ANIM_PCH_HEADER): (ANIM_PCH_THROUGH, ANIM_PCH_UNIT),
               os.path.basename(build.STREAMING_PCH_HEADER): (STREAMING_PCH_THROUGH, STREAMING_PCH_UNIT),
               os.path.basename(build.MTIMER_PCH_HEADER): (MTIMER_PCH_THROUGH, MTIMER_PCH_UNIT),
               os.path.basename(build.TASKATTACK_PCH_HEADER): (TASKATTACK_PCH_THROUGH, TASKATTACK_PCH_UNIT),
               os.path.basename(build.COLLISION_PCH_HEADER): (COLLISION_PCH_THROUGH, COLLISION_PCH_UNIT),
               os.path.basename(build.BUILDING_PCH_HEADER): (BUILDING_PCH_THROUGH, BUILDING_PCH_UNIT),
               os.path.basename(build.SCRIPT_PCH_HEADER): (SCRIPT_PCH_THROUGH, SCRIPT_PCH_UNIT),
               os.path.basename(build.PIPES_PCH_HEADER): (PIPES_PCH_THROUGH, PIPES_PCH_UNIT),
               os.path.basename(build.ENTRYEXITS_PCH_HEADER): (ENTRYEXITS_PCH_THROUGH, ENTRYEXITS_PCH_UNIT),
               os.path.basename(build.EFFECT2D_PCH_HEADER): (EFFECT2D_PCH_THROUGH, EFFECT2D_PCH_UNIT),
               os.path.basename(build.CONTROLLERCONFIG_PCH_HEADER): (CONTROLLERCONFIG_PCH_THROUGH, CONTROLLERCONFIG_PCH_UNIT),
               os.path.basename(build.TASKGOTO_PCH_HEADER): (TASKGOTO_PCH_THROUGH, TASKGOTO_PCH_UNIT),
               os.path.basename(build.STATS_PCH_HEADER): (STATS_PCH_THROUGH, STATS_PCH_UNIT),
               os.path.basename(build.TASKALLOCATOR_PCH_HEADER): (TASKALLOCATOR_PCH_THROUGH, TASKALLOCATOR_PCH_UNIT)}
PCH_UNIT_TEXT = ("// What VS.NET 2002 makes the game's precompiled header from (/Yc of the forced include {through}, through"
                 " the\n// pragma), as tools/build.py does (pch_flags). Written by tools/gen-ide.py.\n#pragma hdrstop\n")
VC6_CL = r"deps\vc6\BIN\CL.EXE"


def element(out, depth, tag, attributes, children=None, close=False):
    """A 7.00 element: its attributes a line each, `>` or `/>` on the last one's line. children: a function writing
    them at depth + 1, or None for an empty element (`/>`, or `>` and its end tag if close)."""
    tabs = "\t" * depth
    out.append(f"{tabs}<{tag}")
    lines = [f"{tabs}\t{key}={attr(value)}" for key, value in attributes]
    end = "/>" if children is None and not close else ">"
    if lines:
        lines[-1] += end
        out.extend(lines)
    else:
        out[-1] += end
    if children is not None:
        children(depth + 1)
    if children is not None or close:
        out.append(f"{tabs}</{tag}>")


def vs2002_project(name, project_guid, keyword, configurations, files, depth_of_files=2):
    """A 7.00 .vcproj. configurations: (name, its attributes, its tools as (name, attributes)); files: the Files
    element's writer."""
    out = ['<?xml version="1.0" encoding = "Windows-1252"?>']

    def top(depth):
        def platforms(d):
            element(out, d, "Platform", [("Name", "Win32")])

        element(out, depth, "Platforms", [], platforms)

        def configs(d):
            for configuration, attributes, tools in configurations:
                def these(dd, tools=tools):
                    for tool, settings in tools:
                        element(out, dd, "Tool", [("Name", tool)] + settings)

                element(out, d, "Configuration", [("Name", f"{configuration}|Win32")] + attributes, these)

        element(out, depth, "Configurations", [], configs)
        element(out, depth, "Files", [], lambda d: files(out, d))
        element(out, depth, "Globals", [], close=True)

    element(out, 0, "VisualStudioProject", [("ProjectType", "Visual C++"), ("Version", "7.00"), ("Name", name),
                                             ("ProjectGUID", project_guid), ("Keyword", keyword)], top)
    out.append("")
    return "\r\n".join(out)


def filtered(paths, prefix, per_file, configurations):
    """A writer (out, depth) of the Files element's filters, a folder each below prefix, and each file with what
    per_file(path, configuration) gives it in each of the configurations: a list of FileConfiguration elements as
    (attributes, tools)."""
    def folder(out, depth, here_prefix, items):
        here = [parts for parts in items if len(parts) == 1]
        below = {}
        for parts in items:
            if len(parts) > 1:
                below.setdefault(parts[0], []).append(parts[1:])
        for name in sorted(below, key=lambda name: (name.lower(), name)):
            element(out, depth, "Filter", [("Name", name)],
                    lambda d, name=name: folder(out, d, here_prefix + name + "\\", below[name]))
        for parts in here:
            path = here_prefix + parts[0]

            def file_configurations(d, path=path):
                for configuration in configurations:
                    for attributes, tools in per_file(path, configuration):
                        def these(dd, tools=tools):
                            for tool, settings in tools:
                                element(out, dd, "Tool", [("Name", tool)] + settings)

                        element(out, d, "FileConfiguration", [("Name", f"{configuration}|Win32")] + attributes, these)

            element(out, depth, "File", [("RelativePath", relative_vs2002(path))], file_configurations, close=True)

    return lambda out, depth: folder(out, depth, prefix, [path[len(prefix):].split("\\") for path in paths])


def relative_vs2002(path):
    """A path of the repository from ide/vs2002/; the precompiled header's units are in that folder."""
    return path[len("ide\\vs2002\\"):] if path.startswith("ide\\vs2002\\") else FROM_VS2002 + path


def stem(path):
    """build.py's name for a file's object: its path from the root with underscores (compile_key)."""
    return path.replace("\\", "_").rsplit(".", 1)[0]


def vs2002(paths):
    """ide/vs2002/: the solution, the game's static library (cl 13), RenderWare's objects (VC6, a custom build step a
    file) and gtasa, which links them (ide.py, link7.py) and, until LINK 7.0 is build.py's link, runs build.py."""
    written = {}
    game_paths = [p for p in paths if p.startswith("src\\") and not p.startswith("src\\RenderWare\\")]
    rw_paths = [p for p in paths if p.startswith("src\\RenderWare\\")]
    includes = ";".join(FROM_VS2002 + p for p in VS2002_INCLUDES)
    guids = {name: guid(f"ide/vs2002/{name}.vcproj") for name in ("gtasa", "game", "renderware")}
    # game's and renderware's configurations: the matching build's compiles and the non-matching build's
    compiles = list(VS2002_OUTPUTS)

    # the game: cl 13 of VS.NET 2002 itself, a static library of every game file; link7.py takes the objects
    pch_units = [f"ide\\vs2002\\{unit}" for unit, _ in PCH_UNITS.values()]
    for unit in pch_units:
        written[f"vs2002/{unit.rsplit(BACKSLASH, 1)[1]}"] = PCH_UNIT_TEXT.format(through=PCH_THROUGH).replace("\n", "\r\n")
    second_units = {f"ide\\vs2002\\{unit[0]}": (through, unit) for through, unit in SECOND_PCHS.values()}
    for path, (through, unit) in second_units.items():
        pch_units.append(path)
        written[f"vs2002/{unit[0]}"] = PCH_UNIT_TEXT.format(through=through).replace("\n", "\r\n")

    def compiler(configuration):
        return [
            ("Optimization", "2"),  # /O2
            ("AdditionalIncludeDirectories", includes),
            ("IgnoreStandardIncludePath", "TRUE"),  # /X: deps/'s headers, in build.py's order
            *([("PreprocessorDefinitions", "NONMATCHING")] if configuration == "NonMatching" else []),
            ("ExceptionHandling", "TRUE"),  # /GX
            ("RuntimeLibrary", "0"),  # /MT
            ("DefaultCharIsUnsigned", "TRUE"),  # /J
            ("EnableFunctionLevelLinking", "TRUE"),  # /Gy
            ("UsePrecompiledHeader", "3"),  # /Yu
            ("PrecompiledHeaderThrough", PCH_THROUGH),
            ("PrecompiledHeaderFile", "$(IntDir)/" + PCH_CREATOR[1]),
            ("ForcedIncludeFiles", PCH_THROUGH),  # /FI
            ("SuppressStartupBanner", "TRUE"),  # /nologo
            ("DebugInformationFormat", "0"),
        ]

    def output(configuration):
        return FROM_VS2002 + VS2002_OUTPUTS[configuration]

    def game_tools(configuration):
        return [("VCCLCompilerTool", compiler(configuration)), ("VCCustomBuildTool", []),
                ("VCLibrarianTool", [("OutputFile", "$(OutDir)/game.lib"), ("SuppressStartupBanner", "TRUE")]),
                ("VCPostBuildEventTool", []), ("VCPreBuildEventTool", []), ("VCPreLinkEventTool", []),
                ("VCResourceCompilerTool", [])]

    def game_file(path, configuration):
        lower = path.lower()
        creators = [(PCH_CREATOR[0], PCH_CREATOR[1])] + [(f"ide\\vs2002\\{unit}", pch) for unit, pch in PCH_UNITS.values()]
        for unit, pch in creators:
            if path == unit:
                # /Yc with no name (through the unit's #pragma hdrstop), into the C++ or the C precompiled header
                return [([], [("VCCLCompilerTool", [("UsePrecompiledHeader", "1"),
                                                    ("PrecompiledHeaderThrough", ""),
                                                    ("PrecompiledHeaderFile", "$(IntDir)/" + pch)])])]
        if path in second_units:
            # /Yc with no name of the second or third header, force-included in place of PCH_THROUGH
            through, unit = second_units[path]
            return [([], [("VCCLCompilerTool", [("UsePrecompiledHeader", "1"),
                                                ("PrecompiledHeaderThrough", ""),
                                                ("PrecompiledHeaderFile", "$(IntDir)/" + unit[1]),
                                                ("ForcedIncludeFiles", through + ";$(NoInherit)")])])]
        second = build.second_pch_header(path.replace(BACKSLASH, "/"))
        if second:
            # build.EMPTY_PCH_UNITS and MATHS_PCH_UNITS: /FI and /Yu of their header in place of the project's
            through, unit = SECOND_PCHS[os.path.basename(second)]
            return [([], [("VCCLCompilerTool", [("PrecompiledHeaderThrough", through),
                                                ("PrecompiledHeaderFile", "$(IntDir)/" + unit[1]),
                                                ("ForcedIncludeFiles", through + ";$(NoInherit)")])])]
        if not build.uses_pch(path.replace(BACKSLASH, "/")):
            # build.NO_PCH_UNITS: "Not Using Precompiled Headers" (0) and no forced include either, as build.py compiles
            # them; a file's list setting adds to the project's unless it's $(NoInherit) (VCProjectEngine.dll has it)
            return [([], [("VCCLCompilerTool", [("UsePrecompiledHeader", "0"),
                                                ("ForcedIncludeFiles", "$(NoInherit)")])])]
        if lower.endswith(".c"):
            return [([], [("VCCLCompilerTool", [("PrecompiledHeaderFile", "$(IntDir)/" + PCH_UNITS[".c"][1])])])]
        if lower.endswith(".rc"):
            # the resources are the matching build's (build/rsrc), which link7.py links
            return [([("ExcludedFromBuild", "TRUE")], [("VCResourceCompilerTool", [])])]
        return []

    game_files = filtered(game_paths, "src\\Game\\", game_file, compiles)
    pch_files = filtered(pch_units, "ide\\vs2002\\", game_file, compiles)

    def both(out, depth):
        element(out, depth, "Filter", [("Name", "Precompiled header")], lambda d: pch_files(out, d))
        game_files(out, depth)

    game_configurations = [(c, [("OutputDirectory", output(c)), ("IntermediateDirectory", output(c) + "\\game"),
                                ("ConfigurationType", "4")], game_tools(c)) for c in compiles]
    written["vs2002/game.vcproj"] = vs2002_project("game", guids["game"], "Win32Proj", game_configurations, both)

    # RenderWare: VC6 SP5's cl from deps/, which VS.NET 2002 can't use as its own compiler, a custom build step a file
    # in a Utility project (ConfigurationType 10, as the installer's LocalizedHelloWorld/Resources sample has its
    # resgen steps), with build.py's flags; link7.py makes the archives
    def vc6(configuration):
        return (f'"{FROM_VS2002}{VC6_CL}" /nologo /c /O2 /Gy /GX /MT /G5 /Ob2 '
                + ("/DNONMATCHING " if configuration == "NonMatching" else "") + "/X "
                + " ".join(f'/I"{FROM_VS2002}{p}"' for p in VS2002_INCLUDES))

    def rw_file(path, configuration):
        if not path.lower().endswith(".c"):
            return []
        obj = f"$(IntDir)\\{stem(path)}.obj"
        return [([], [("VCCustomBuildTool", [("Description", f"VC6 {path.rsplit(BACKSLASH, 1)[1]}"),
                                              ("CommandLine", f'{vc6(configuration)} /Fo"{obj}" "$(InputPath)"'),
                                              ("Outputs", obj)])])]

    rw_tools = [("VCCustomBuildTool", []), ("VCPostBuildEventTool", []), ("VCPreBuildEventTool", [])]
    rw_configurations = [(c, [("OutputDirectory", output(c)), ("IntermediateDirectory", output(c) + "\\renderware"),
                              ("ConfigurationType", "10")], rw_tools) for c in compiles]
    written["vs2002/renderware.vcproj"] = vs2002_project(
        "renderware", guids["renderware"], "Win32Proj", rw_configurations,
        filtered(rw_paths, "src\\RenderWare\\", rw_file, compiles))

    # gtasa: what links game's and renderware's objects with LINK 7.0. NormalX32 is a Makefile project of link7.py
    # --nonmatching --compiled. NATIVE's are Utility projects: the link as the custom build step, postlink.py's passes
    # and the comparison as the post-build step. Compact and NormalMatching, until they're NATIVE's, are build.py
    # (#3736)
    def compiled(configuration):
        return f" --compiled {VS2002_OUTPUTS['NonMatching' if configuration == 'NormalX32' else 'Matching']}"

    def nmake(configuration, extra=""):
        return [("VCNMakeTool", [("BuildCommandLine", command("build", configuration) + extra),
                                 ("ReBuildCommandLine", command("rebuild", configuration) + extra),
                                 ("CleanCommandLine", command("clean", configuration) + extra),
                                 ("Output", from_project(OUTPUTS[configuration]))])]

    def gtasa(configuration):
        folder = [("OutputDirectory", from_project("build")),
                  ("IntermediateDirectory", from_project(f"build\\ide\\vs2002\\{configuration}\\gtasa"))]
        if configuration == "NormalX32":
            return configuration, folder + [("ConfigurationType", "0")], nmake(configuration, compiled(configuration))
        if configuration not in NATIVE_BUILDS:
            return configuration, folder + [("ConfigurationType", "0")], nmake(configuration)
        builds = NATIVE_BUILDS[configuration]
        link = [("Description", r"LINK 7.0 links build\link7\gta_sa.exe (tools\link7.py --matching --compiled)"),
                ("CommandLine", command("link", builds) + compiled(builds)), ("Outputs", ALWAYS_LINKS)]
        passes = [("Description", NATIVE_PASSES[builds]),
                  ("CommandLine", command("postlink", builds) + compiled(builds))]
        return configuration, folder + [("ConfigurationType", "10")], [
            ("VCCustomBuildTool", link), ("VCPostBuildEventTool", passes), ("VCPreBuildEventTool", [])]

    written["vs2002/gtasa.vcproj"] = vs2002_project("gtasa", guids["gtasa"], "MakeFileProj",
                                                    [gtasa(c) for c in VS2002_CONFIGURATIONS], lambda out, depth: None)

    # the solution: NormalX32 and NATIVE's build game and renderware first, in their configurations; Compact and
    # NormalMatching, while they're build.py, build gtasa alone
    lines = ["Microsoft Visual Studio Solution File, Format Version 7.00"]
    for name in ("gtasa", "game", "renderware"):
        lines += [f'Project("{VC_PROJECT}") = "{name}", "{name}.vcproj", "{guids[name]}"', "EndProject"]
    lines += ["Global", "\tGlobalSection(SolutionConfiguration) = preSolution"]
    lines += [f"\t\tConfigName.{i} = {c}" for i, c in enumerate(VS2002_CONFIGURATIONS)]
    lines += ["\tEndGlobalSection", "\tGlobalSection(ProjectDependencies) = postSolution",
              f"\t\t{guids['gtasa']}.0 = {guids['game']}", f"\t\t{guids['gtasa']}.1 = {guids['renderware']}",
              "\tEndGlobalSection", "\tGlobalSection(ProjectConfiguration) = postSolution"]
    for c in VS2002_CONFIGURATIONS:
        lines += [f"\t\t{guids['gtasa']}.{c}.ActiveCfg = {c}|Win32", f"\t\t{guids['gtasa']}.{c}.Build.0 = {c}|Win32"]
        compile_as = "NonMatching" if c == "NormalX32" else "Matching"
        for name in ("game", "renderware"):
            lines.append(f"\t\t{guids[name]}.{c}.ActiveCfg = {compile_as}|Win32")
            if c == "NormalX32" or c in NATIVE_BUILDS:
                lines.append(f"\t\t{guids[name]}.{c}.Build.0 = {compile_as}|Win32")
    lines += ["\tEndGlobalSection", "\tGlobalSection(ExtensibilityGlobals) = postSolution", "\tEndGlobalSection",
              "\tGlobalSection(ExtensibilityAddIns) = postSolution", "\tEndGlobalSection", "EndGlobal", ""]
    written["vs2002/gtasa.sln"] = "\r\n".join(lines)
    return written


def outputs():
    paths = files()
    written = {"ide.cmd": SHIM.replace("\n", "\r\n")}
    project, project_guid = vcproj(paths)
    written["vs2005/gtasa.vcproj"] = project
    written["vs2005/gtasa.sln"] = solution(("9.00", "# Visual Studio 2005", []), "gtasa.vcproj", project_guid)
    for folder_name, tools_version, version in [
        ("vs2010", "4.0", ("11.00", "# Visual Studio 2010", [])),
        ("vs2025", None, ("12.00", "# Visual Studio Version 17", ["VisualStudioVersion = 17.0.31903.59",
                                                                  "MinimumVisualStudioVersion = 10.0.40219.1"])),
    ]:
        project, project_guid = vcxproj(paths, folder_name, tools_version)
        written[f"{folder_name}/gtasa.vcxproj"] = project
        written[f"{folder_name}/gtasa.vcxproj.filters"] = filters(paths, folder_name)
        written[f"{folder_name}/gtasa.sln"] = solution(version, "gtasa.vcxproj", project_guid)
    written.update(vs2002(paths))
    return written


def main():
    check = "--check" in sys.argv
    stale = []
    for name, text in outputs().items():
        path = os.path.join(IDE, *name.split("/"))
        data = text.encode("cp1252" if name.endswith(".vcproj") else "utf-8")
        if os.path.exists(path) and open(path, "rb").read() == data:
            continue
        stale.append(name)
        if not check:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, "wb") as f:
                f.write(data)
    if check:
        for name in stale:
            print(f"ide/{name} isn't what tools/gen-ide.py writes: run it again")
        sys.exit(1 if stale else 0)
    print(f"wrote {len(stale)} files" if stale else "ide/ is up to date")


if __name__ == "__main__":
    main()
