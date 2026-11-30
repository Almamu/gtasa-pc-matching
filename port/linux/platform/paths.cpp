// The port's folders (docs/linux-port.md, phase 6): the game's data folder, which the game reads, and the user
// folder, the only one it writes to.
//
// - The data folder (the one with models\gta3.img and data\gta.dat, as the Windows game's install folder) is the
//   first of: `--data <folder>` (or `--data=<folder>`) on the command line, $GTASA_DATA, the working directory. The
//   port changes to it before anything else, because the game works relative to it: CFileMgr::Initialise takes the
//   working directory as its root and every CFileMgr::SetDir goes back there.
// - The user folder holds what the Windows game keeps in "My Documents\GTA San Andreas User Files" (the saves,
//   gta_sa.set, Gallery, User Tracks, stats.html, replay.rep) and the registry's settings (settings.ini). It's
//   $GTASA_USER_DIR, or $XDG_DATA_HOME/gtasa-pc, or ~/.local/share/gtasa-pc (the XDG base directory spec's default;
//   a relative $XDG_DATA_HOME is ignored, as the spec says).
//
// The game keeps these paths in fixed buffers: CFileMgr's root and current folder are 128 bytes with a folder name
// appended, and a save's name, the user folder's with "\GTASAsf8.b", is copied into 100 bytes
// (CGenericGameStorage::ms_LoadFileName). Windows' paths are short; a Linux one (a Steam library, a deep home) may
// not be. A folder whose path is longer than kGamePathLimit is given to the game as /proc/self/fd/<n> of the folder
// held open, which the kernel resolves to the folder itself.
#include "platform.h"

#include <errno.h>
#include <fcntl.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <map>
#include <string>

// the compat header's renames: this file works on real paths
#undef fopen
#undef chdir
#undef mkdir
#undef getcwd

namespace {

// the longest folder path the game is given as it is: room for CFileMgr's folder names (AUDIO\CONFIG\ ...) and the
// save names in their buffers
const size_t kGamePathLimit = 64;

std::string CurrentDirectory()
{
    char *text = getcwd(NULL, 0);  // glibc's: as long as it takes
    std::string folder = text ? text : ".";
    free(text);
    return folder;
}

std::string Absolute(const std::string &path)
{
    if (path.empty() || path[0] == '/')
        return path;
    return CurrentDirectory() + "/" + path;
}

void MakeFolders(const std::string &path)
{
    for (size_t i = 1; i <= path.size(); i++) {
        if (i == path.size() || path[i] == '/')
            mkdir(path.substr(0, i).c_str(), 0755);
    }
}

// A folder's path as the game may keep it: as it is when it's short enough, else /proc/self/fd/<n> of the folder
// opened once (and kept open: the game may chdir to it any time)
std::string GamePath(const std::string &folder)
{
    if (folder.size() <= kGamePathLimit)
        return folder;
    static std::map<std::string, std::string> aliases;
    std::map<std::string, std::string>::const_iterator found = aliases.find(folder);
    if (found != aliases.end())
        return found->second;
    int fd = open(folder.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (fd < 0)
        return folder;
    char alias[32];
    snprintf(alias, sizeof(alias), "/proc/self/fd/%d", fd);
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "paths: %s is %s for the game\n", folder.c_str(), alias);
    return aliases[folder] = alias;
}

bool IsGameFolder()
{
    return access(ResolvePath("models\\gta3.img").c_str(), R_OK) == 0 &&
           access(ResolvePath("data\\gta.dat").c_str(), R_OK) == 0;
}

}  // namespace

const char *PortUserDirectory()
{
    static std::string folder;
    if (folder.empty()) {
        const char *own = getenv("GTASA_USER_DIR");
        const char *data = getenv("XDG_DATA_HOME");
        const char *home = getenv("HOME");
        if (!home || !*home) {
            struct passwd *user = getpwuid(getuid());
            home = user && user->pw_dir && *user->pw_dir ? user->pw_dir : NULL;
        }
        if (own && *own)
            folder = Absolute(own);
        else if (data && data[0] == '/')
            folder = std::string(data) + "/gtasa-pc";
        else if (home)
            folder = std::string(home) + "/.local/share/gtasa-pc";
        else
            folder = Absolute("gtasa-pc");
        while (folder.size() > 1 && folder[folder.size() - 1] == '/')
            folder.erase(folder.size() - 1);
        MakeFolders(folder);
    }
    return folder.c_str();
}

const char *PortGameUserDirectory()
{
    static std::string folder;
    if (folder.empty())
        folder = GamePath(PortUserDirectory());
    return folder.c_str();
}

bool PortSelectDataDirectory(int *argc, char **argv)
{
    // the user folder first: a relative $GTASA_USER_DIR is the starting folder's
    PortUserDirectory();

    const char *given = NULL;
    int kept = 1;
    for (int i = 1; i < *argc; i++) {
        if (!strcmp(argv[i], "--data") && i + 1 < *argc)
            given = argv[++i];
        else if (!strncmp(argv[i], "--data=", 7))
            given = argv[i] + 7;
        else
            argv[kept++] = argv[i];
    }
    argv[kept] = NULL;
    *argc = kept;

    const char *source = "--data";
    if (!given || !*given) {
        given = getenv("GTASA_DATA");
        source = "GTASA_DATA";
    }
    if (given && *given) {
        if (chdir(ResolvePath(given).c_str()) != 0) {
            fprintf(stderr, "gta_sa: can't open the data folder %s (%s): %s\n", given, source, strerror(errno));
            return false;
        }
    }
    if (!IsGameFolder()) {
        fprintf(stderr,
                "gta_sa: %s isn't the game's folder (no models/gta3.img or data/gta.dat). Give it with\n"
                "        --data <folder>, or GTASA_DATA=<folder>, or start the game from it.\n",
                CurrentDirectory().c_str());
        return false;
    }
    if (getenv("GTASA_PORT_TRACE"))
        fprintf(stderr, "paths: data %s, user %s\n", CurrentDirectory().c_str(), PortUserDirectory());
    return true;
}

extern "C" char *gtasa_getcwd(char *buffer, size_t size)
{
    std::string folder = GamePath(CurrentDirectory());
    if (!buffer || folder.size() + 1 > size) {
        errno = ERANGE;
        return NULL;
    }
    memcpy(buffer, folder.c_str(), folder.size() + 1);
    return buffer;
}
