package io.github.err0rweb.camocw;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.webkit.JavascriptInterface;
import android.webkit.ValueCallback;
import android.webkit.WebChromeClient;
import android.webkit.WebView;
import android.widget.FrameLayout;
import android.widget.Toast;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;

/** Affiche l'application web embarquée et gère la sauvegarde / restauration de fichiers. */
public class MainActivity extends Activity {
    private static final int SAVE = 1, OPEN = 2;
    private WebView web;
    private String backup;
    private ValueCallback<Uri[]> picker;

    @Override
    protected void onCreate(Bundle saved) {
        super.onCreate(saved);
        web = new WebView(this);
        web.getSettings().setJavaScriptEnabled(true);
        web.getSettings().setDomStorageEnabled(true);
        web.setBackgroundColor(0xff0d0f12);
        web.addJavascriptInterface(this, "AndroidApp");
        // Le WebChromeClient active aussi les boîtes alert, confirm et prompt.
        web.setWebChromeClient(new WebChromeClient() {
            @Override
            public boolean onShowFileChooser(WebView v, ValueCallback<Uri[]> callback, FileChooserParams params) {
                if (picker != null) picker.onReceiveValue(null);
                picker = callback;
                Intent i = new Intent(Intent.ACTION_OPEN_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE).setType("*/*");
                startActivityForResult(i, OPEN);
                return true;
            }
        });
        FrameLayout root = new FrameLayout(this);
        root.setFitsSystemWindows(true);
        root.setBackgroundColor(0xff0d0f12);
        root.addView(web);
        setContentView(root);
        web.loadUrl("file:///android_asset/index.html");
    }

    @JavascriptInterface
    public void save(String json) {
        runOnUiThread(() -> {
            backup = json;
            Intent i = new Intent(Intent.ACTION_CREATE_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE)
                    .setType("application/json").putExtra(Intent.EXTRA_TITLE, "camo-tracker-sauvegarde.json");
            startActivityForResult(i, SAVE);
        });
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        Uri uri = result == RESULT_OK && data != null ? data.getData() : null;
        if (request == OPEN && picker != null) {
            picker.onReceiveValue(uri == null ? null : new Uri[] { uri });
            picker = null;
        } else if (request == SAVE && uri != null && backup != null) {
            try (OutputStream out = getContentResolver().openOutputStream(uri, "wt")) {
                out.write(backup.getBytes(StandardCharsets.UTF_8));
                Toast.makeText(this, "Sauvegarde enregistrée", Toast.LENGTH_SHORT).show();
            } catch (Exception e) {
                Toast.makeText(this, "Échec de la sauvegarde", Toast.LENGTH_LONG).show();
            }
        }
    }

    @Override
    public void onBackPressed() {
        // Depuis une arme, revient à la liste ; depuis la liste, quitte.
        web.evaluateJavascript("current ? (current = null, render(), true) : false",
                handled -> { if (!"true".equals(handled)) finish(); });
    }
}
