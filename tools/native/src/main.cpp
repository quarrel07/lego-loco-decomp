// Entry point of one native compiler program. NATIVECC_IMAGE is the original .EXE
// (its data sections are loaded from it); the code is the translation linked in.
#include <cstdlib>
int rt_main(const char* image, int argc, char** argv);
int main(int argc, char** argv) { return rt_main(NATIVECC_IMAGE, argc, argv); }
