# Clawd Catch (.nwa)

Version application NumWorks du jeu `numworks/clawd.py`.

## Compiler

Il faut `arm-none-eabi-gcc` et Node.js (le SDK `nwlink` est telecharge par `npx`).

```shell
# macOS : brew install numworks/tap/arm-none-eabi-gcc node
# Debian/Ubuntu : sudo apt install gcc-arm-none-eabi libnewlib-arm-none-eabi nodejs npm
make clean && make build
```

Le fichier obtenu est `output/app.nwa`.

## Installer

- Sur https://my.numworks.com/apps : envoyer `output/app.nwa`.
- Ou calculatrice branchee en USB : `make run`.
