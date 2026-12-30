#!/bin/sh
# Construit l'APK sans Gradle.
# Requis : JDK 17+, ANDROID_PLATFORM (dossier contenant android.jar), ANDROID_TOOLS (build-tools),
# KEYSTORE et KEYSTORE_PASS (gardez la même clé pour pouvoir mettre l'application à jour).
set -eu
cd "$(dirname "$0")"
OUT=build
rm -rf "$OUT" && mkdir -p "$OUT/assets" "$OUT/classes"
JAR="$ANDROID_PLATFORM/android.jar"
cp ../index.html ../app.js ../data.js ../style.css ../icon.svg ../manifest.webmanifest "$OUT/assets/"
"$ANDROID_TOOLS/aapt2" compile --dir res -o "$OUT/res.zip"
"$ANDROID_TOOLS/aapt2" link -I "$JAR" --manifest AndroidManifest.xml -A "$OUT/assets" -o "$OUT/base.apk" "$OUT/res.zip"
javac -Xlint:-options -source 8 -target 8 -classpath "$JAR:$ANDROID_TOOLS/core-lambda-stubs.jar" -d "$OUT/classes" java/*.java
"$ANDROID_TOOLS/d8" --min-api 24 --lib "$JAR" --output "$OUT" $(find "$OUT/classes" -name '*.class')
(cd "$OUT" && zip -q base.apk classes.dex)
"$ANDROID_TOOLS/zipalign" -f 4 "$OUT/base.apk" "$OUT/aligned.apk"
"$ANDROID_TOOLS/apksigner" sign --ks "$KEYSTORE" --ks-pass env:KEYSTORE_PASS --out "$OUT/camo-tracker-cw.apk" "$OUT/aligned.apk"
"$ANDROID_TOOLS/apksigner" verify "$OUT/camo-tracker-cw.apk"
