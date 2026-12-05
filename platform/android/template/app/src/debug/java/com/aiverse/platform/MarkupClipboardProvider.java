package com.aiverse.platform;

import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.ContentProvider;
import android.content.ContentValues;
import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.database.Cursor;
import android.database.MatrixCursor;
import android.net.Uri;
import android.os.ParcelFileDescriptor;
import android.provider.OpenableColumns;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.Arrays;
import java.util.Comparator;
import java.util.UUID;

// Debug variant only. No exported provider or directory traversal; the system
// clipboard grants the receiving app temporary read access to a single URI.
public final class MarkupClipboardProvider extends ContentProvider {
    private static final String SUFFIX = ".aiverse.markup";
    private static final int MAX_BYTES = 16 * 1024 * 1024;
    private static final int MAX_FILES = 8;
    private static final long MAX_AGE_MS = 24L * 60 * 60 * 1000;

    private static boolean debug(Context c) {
        return c != null && (c.getApplicationInfo().flags & ApplicationInfo.FLAG_DEBUGGABLE) != 0;
    }
    private static File directory(Context c) {
        return new File(c.getCacheDir(), "markup-clipboard");
    }
    private static boolean token(String name) {
        return name != null && name.matches("[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}\\.png");
    }
    private static boolean png(byte[] bytes) {
        return bytes != null && bytes.length >= 8 && bytes.length <= MAX_BYTES &&
            (bytes[0] & 255) == 137 && bytes[1] == 80 && bytes[2] == 78 && bytes[3] == 71 &&
            bytes[4] == 13 && bytes[5] == 10 && bytes[6] == 26 && bytes[7] == 10;
    }
    private static void prune(File dir, String keep) {
        File[] files = dir.listFiles(f -> f.isFile() && token(f.getName()));
        if (files == null) return;
        Arrays.sort(files, Comparator.comparingLong(File::lastModified).reversed());
        long now = System.currentTimeMillis();
        int retained = 0;
        for (File f : files) {
            if (f.getName().equals(keep)) { ++retained; continue; }
            if (retained >= MAX_FILES - 1 || now - f.lastModified() > MAX_AGE_MS) {
                if (!f.delete()) ++retained;
            } else ++retained;
        }
    }

    // Invoked through the Activity class loader from the native game thread.
    // No implicit upload, MediaStore entry, broad storage permission or chooser.
    public static synchronized boolean copyPng(Context context, byte[] bytes) {
        if (!debug(context) || !png(bytes)) return false;
        File target = null;
        try {
            File dir = directory(context);
            if (!dir.isDirectory() && !dir.mkdirs()) return false;
            ClipboardManager manager = (ClipboardManager) context.getSystemService(Context.CLIPBOARD_SERVICE);
            if (manager == null) return false;
            String name = UUID.randomUUID().toString() + ".png";
            target = new File(dir, name);
            if (!target.createNewFile()) return false;
            try (FileOutputStream stream = new FileOutputStream(target)) {
                stream.write(bytes);
            }
            Uri uri = new Uri.Builder().scheme("content")
                .authority(context.getPackageName() + SUFFIX).appendPath(name).build();
            manager.setPrimaryClip(ClipData.newUri(context.getContentResolver(), "MARKUP image", uri));
            // Clipboard already owns this URI. Cleanup failure must not invalidate it.
            try { prune(dir, name); } catch (RuntimeException ignored) {}
            return true;
        } catch (IOException | RuntimeException e) {
            if (target != null) target.delete();
            return false;
        }
    }

    @Override public boolean onCreate() { return debug(getContext()); }
    private File resolve(Uri uri) throws FileNotFoundException {
        Context c = getContext();
        if (!debug(c) || uri == null || !"content".equals(uri.getScheme()) ||
            !(c.getPackageName() + SUFFIX).equals(uri.getAuthority()) ||
            uri.getPathSegments().size() != 1 || !token(uri.getLastPathSegment()))
            throw new FileNotFoundException("Invalid MARKUP image");
        File f = new File(directory(c), uri.getLastPathSegment());
        if (!f.isFile() || f.length() <= 0 || f.length() > MAX_BYTES)
            throw new FileNotFoundException("MARKUP image unavailable");
        return f;
    }
    @Override public String getType(Uri uri) {
        try { resolve(uri); return "image/png"; }
        catch (FileNotFoundException e) { return null; }
    }
    @Override public ParcelFileDescriptor openFile(Uri uri, String mode) throws FileNotFoundException {
        if (!"r".equals(mode)) throw new FileNotFoundException("Read only");
        return ParcelFileDescriptor.open(resolve(uri), ParcelFileDescriptor.MODE_READ_ONLY);
    }
    @Override public Cursor query(Uri uri, String[] projection, String selection,
                                  String[] selectionArgs, String sortOrder) {
        try {
            File f = resolve(uri);
            String[] columns = projection != null ? projection :
                new String[]{OpenableColumns.DISPLAY_NAME, OpenableColumns.SIZE};
            MatrixCursor cursor = new MatrixCursor(columns);
            Object[] row = new Object[columns.length];
            for (int i = 0; i < columns.length; ++i) {
                if (OpenableColumns.DISPLAY_NAME.equals(columns[i])) row[i] = "markup.png";
                else if (OpenableColumns.SIZE.equals(columns[i])) row[i] = f.length();
            }
            cursor.addRow(row);
            return cursor;
        } catch (FileNotFoundException e) { return null; }
    }
    @Override public Uri insert(Uri uri, ContentValues values) { throw new UnsupportedOperationException(); }
    @Override public int update(Uri uri, ContentValues values, String selection, String[] args) {
        throw new UnsupportedOperationException();
    }
    @Override public int delete(Uri uri, String selection, String[] args) {
        throw new UnsupportedOperationException();
    }
}
