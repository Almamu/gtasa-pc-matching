// The Windows exes' crash report (#5619; the Linux and macOS port's is port/linux/platform/crash_report.cpp): an
// exception nothing handles writes crash-<date>-<time>.txt and a small minidump, crash-<date>-<time>.dmp, in the user
// folder (Documents\GTA San Andreas User Files). The OS's own handling then goes on as before.
#pragma once

// After the user folder is known (InitUserDirectories). `describe` writes the game's state for the report; it runs on
// the reporter's thread while the crashed one waits, and a fault in it only loses that line
void CrashReportInstall(const char *userFolder, void (*describe)(char *text, unsigned size));

// $GTASA_PORT_CRASH_TEST=main or worker: a null pointer written through on the main thread, or on a thread of its own
// (named CrashTest), to check the report. Test only
void CrashReportTest(const char *which);
