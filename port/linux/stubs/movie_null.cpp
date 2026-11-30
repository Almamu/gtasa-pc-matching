// Movies (platform.h's PortMovie*) until phase 5's MPEG-1 decoder: none plays, so osw_linux.cpp's state machine goes
// straight past Logo.mpg and GTAtitles.mpg, as osw.cpp does when it can't make its DirectShow player.
#include "../platform/platform.h"

bool PortMovieOpen(const char *) { return false; }
bool PortMovieUpdate() { return false; }
void PortMovieClose() {}
