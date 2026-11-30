#!/usr/bin/env python3
"""Runs the Linux port's SDL2 build on a virtual X display (Xvfb) and reports what its window did.

usage: xvfb-check.py GTA_SA DATA_DIR [--seconds N] [--keys "Return Return"] [--after N] [--wm openbox]
                     [--windowed] [--close sigterm|wm] [--env NAME=VALUE ...]

It starts Xvfb on a free display (and a window manager if --wm names one: full screen needs one), runs GTA_SA with
--data DATA_DIR and GTASA_PORT_TRACE, waits --seconds, sends --keys through XTEST (xdotool) and waits --after more,
reports the window (title, size, map state, _NET_WM_STATE), then closes the game: SIGTERM, which SDL turns into its
quit event as for the window's close button, or Alt+F4 through the window manager (--close wm). It prints the game
states the trace passed, how the game ended and the trace's SDL2 lines, and exits 0 if the window was viewable and
the game exited 0 by itself after the close, with no crash printed.

The user folder is a fresh temporary one unless $GTASA_USER_DIR is set. The game never sees the desktop's display:
WAYLAND_DISPLAY is dropped and SDL_VIDEODRIVER is x11. Needs Xvfb, xdotool, xwininfo and xprop on PATH:
`nix-shell nix/linux-port-shell.nix --arg withXvfb true` has them. Not one of the matching build's tools.
"""
import argparse
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time


def free_display():
    for n in range(90, 200):
        if not os.path.exists("/tmp/.X11-unix/X%d" % n) and not os.path.exists("/tmp/.X%d-lock" % n):
            return ":%d" % n
    sys.exit("no free X display number")


def wait_for_socket(display, process):
    socket = "/tmp/.X11-unix/X" + display[1:]
    for _ in range(100):
        if os.path.exists(socket) or process.poll() is not None:
            return
        time.sleep(0.1)


def x(display, *args):
    env = dict(os.environ, DISPLAY=display)
    return subprocess.run(args, env=env, capture_output=True, text=True).stdout


def window_report(display):
    ids = x(display, "xdotool", "search", "--name", "San Andreas").split()
    if not ids:
        return None
    wid = ids[0]
    info = x(display, "xwininfo", "-id", wid)
    field = lambda name: (re.search(r"%s:\s*(.*)" % name, info) or [None, "?"])[1].strip()
    state = x(display, "xprop", "-id", wid, "_NET_WM_STATE")
    return {
        "title": x(display, "xdotool", "getwindowname", wid).strip(),
        "size": "%sx%s" % (field("Width"), field("Height")),
        "map state": field("Map State"),
        "_NET_WM_STATE": state.split("=", 1)[1].strip() if "=" in state else "none",
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("game")
    parser.add_argument("data")
    parser.add_argument("--seconds", type=float, default=30)
    parser.add_argument("--keys", help="xdotool key names, sent one every 2 s")
    parser.add_argument("--after", type=float, default=20)
    parser.add_argument("--wm", help="a window manager to run on the display (full screen needs one)")
    parser.add_argument("--windowed", action="store_true", help="GTASA_PORT_WINDOWED: a window of the mode's size")
    parser.add_argument("--close", choices=["sigterm", "wm"], default="sigterm")
    parser.add_argument("--screen", default="1280x1024x24")
    parser.add_argument("--env", action="append", default=[])
    parser.add_argument("--log", help="keep the game's output here")
    args = parser.parse_args()

    for tool in ["Xvfb", "xdotool", "xwininfo", "xprop"] + ([args.wm] if args.wm else []):
        if not shutil.which(tool):
            sys.exit("%s isn't on PATH (nix-shell nix/linux-port-shell.nix --arg withXvfb true)" % tool)

    display = free_display()
    work = tempfile.mkdtemp(prefix="gtasa-xvfb-")
    xvfb = subprocess.Popen(["Xvfb", display, "-screen", "0", args.screen, "-nolisten", "tcp"],
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    wm = None
    game = None
    try:
        wait_for_socket(display, xvfb)
        if args.wm:
            wm = subprocess.Popen([args.wm], env=dict(os.environ, DISPLAY=display),
                                  stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            time.sleep(1)

        env = dict(os.environ, DISPLAY=display, SDL_VIDEODRIVER="x11", GTASA_PORT_TRACE="1")
        env.pop("WAYLAND_DISPLAY", None)
        env.setdefault("GTASA_USER_DIR", os.path.join(work, "user"))
        if args.windowed:
            env["GTASA_PORT_WINDOWED"] = "1"
        for item in args.env:
            name, _, value = item.partition("=")
            env[name] = value
        log_path = args.log or os.path.join(work, "game.log")
        with open(log_path, "w") as log:
            game = subprocess.Popen([os.path.abspath(args.game), "--data", args.data], env=env, stdout=log,
                                    stderr=subprocess.STDOUT)
            time.sleep(args.seconds)
            if args.keys and game.poll() is None:
                x(display, "xdotool", "key", "--delay", "2000", *args.keys.split())
                time.sleep(args.after)

            window = window_report(display)
            ended_early = game.poll()
            if ended_early is None:
                if args.close == "wm":
                    x(display, "xdotool", "key", "alt+F4")
                else:
                    game.send_signal(signal.SIGTERM)
                try:
                    code = game.wait(30)
                except subprocess.TimeoutExpired:
                    game.send_signal(signal.SIGABRT)  # the crash handler prints a backtrace
                    time.sleep(3)
                    game.kill()
                    code = "hung after the close (SIGABRT for a backtrace)"
            else:
                code = "ended before the close: %s" % ended_early

        with open(log_path, errors="replace") as log:
            text = log.read()
        states = re.findall(r"^game state (\d+)", text, re.M)
        print("window:", window if window else "none")
        print("game states:", " ".join(states))
        for line in text.splitlines():
            if line.startswith(("SDL2:", "SDL_", "signal ", "error:")):
                print(line)
        print("exit:", code)
        if args.log:
            print("log:", log_path)
        # a crash on another thread while the game exits can print its "signal" line and still end in exit 0 (#4601)
        crashed = re.search(r"^signal \d+", text, re.M) is not None
        ok = window is not None and window["map state"] == "IsViewable" and code == 0 and not crashed
        return 0 if ok else 1
    finally:
        for process in (game, wm, xvfb):
            if process and process.poll() is None:
                process.kill()
                process.wait()
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
