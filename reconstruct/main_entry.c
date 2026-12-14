/* Host entry shim: keep the reconstructed DOS main available as a callable
 * function for real front ends (sokol runner, trace harness) while preserving
 * a conventional main() for the compile/link verification binary. */
#include "fdps_orig.h"

int main(int argc, char **argv, char **envp) {
    return fdps_game_main(argc, argv, envp);
}
