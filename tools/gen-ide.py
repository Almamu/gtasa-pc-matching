#!/usr/bin/env python3
"""Writes the IDE projects in ide/ from the repository's file list (ide/README.md, #3740).

usage: gen-ide.py [--check]

Every file of src/ git tracks goes in the projects, in filters that follow its folders, so that the IDE can browse and
search them; nothing in them is compiled by the IDE. They're NMake (Makefile) projects whose Build, Rebuild and Clean
run ide/ide.cmd, which runs tools/ide.py, and they have a Matching and a NonMatching configuration:

- ide/vs2005/: gtasa.sln and gtasa.vcproj, Visual Studio 2005's formats (solution 9.00, project 8.00);
- ide/vs2010/: gtasa.sln, gtasa.vcxproj and its .filters, Visual Studio 2010's (solution 11.00, ToolsVersion 4.0);
- ide/vs2025/: the same for Visual Studio 2012 and later, 2022 and 2026 among them (solution 12.00, no ToolsVersion,
  the installed Visual Studio's own platform toolset, which an NMake project only needs to load).

Run it again whenever a file of src/ is added, removed or renamed, and commit what changes. --check writes nothing and
exits 1 if any of them isn't what it would write. The output only depends on the file list, as the GUIDs are made
from fixed names, so it's the same on any machine.
"""
import os
import subprocess
import sys
import uuid
from xml.sax.saxutils import escape

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IDE = os.path.join(ROOT, "ide")
NAME = "gtasa"
CONFIGURATIONS = ["Matching", "NonMatching"]
# what each configuration's build gives, to debug, relative to the repository
OUTPUTS = {"Matching": r"build\gta_sa.exe", "NonMatching": r"build\link7\gta_sa_nonmatching.exe"}
# for IntelliSense only: where build.py's cl finds headers (build.INCLUDES and vc7.env), and its forced include
INCLUDES = [r"src", r"deps\rw36\RW36\Graphics\rwsdk\include\d3d9", r"deps\vc7\INCLUDE", r"deps\vc7\PLATFORMSDK\Include",
            r"deps\dx90bsdk\sdk\Include"]
FORCED_INCLUDE = r"src\Game\precompiled.h"
DEFINES = {"Matching": ["WIN32", "_WINDOWS", "_MT"], "NonMatching": ["WIN32", "_WINDOWS", "_MT", "NONMATCHING"]}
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
rem What the IDE projects run, see ide\\README.md: ide.cmd build, rebuild or clean, then Matching or NonMatching.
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
