Atelier Spirale 1.0.1: source code (GNU General Public License v3.0)

This is the complete corresponding source of the NumWorks app atelierspirale.nwa that NumGames
publishes for Atelier Spirale (sha256 40e9922dc345d32ba17b7cca6104d42728dc5ea28509e7d7ebc861281eae6440), taken from the commit that produced that build (2cee8e9e8110c2eeeb3d0974e427ef7227f25f65).

The game is licensed under the GNU GPL v3.0 (COPYING), because it includes code from NumPlay by Mason Chen
(https://github.com/Mason363/NumPlay, GPL-3.0): epsilon_app.h, epsilon_files.h.

Build (macOS or Linux):
  1. Install the Arm GNU toolchain (arm-none-eabi-gcc with newlib; the published build used 14.2) and Node.js.
  2. cd games/atelierspirale && npm ci && make build
  3. The app is games/atelierspirale/build/atelierspirale.nwa (other compiler versions may produce different bytes).

Files: games/atelierspirale/ (the game) and games/common/epsilon_app.h, games/common/epsilon_files.h, games/common/numgames_brand.h (included by it).
Left out because the build does not use them: the game's docs, tests and maintainers' notes.
