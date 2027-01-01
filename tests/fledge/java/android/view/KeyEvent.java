package android.view;

/** Stands in for Android's class in tests/fledge/android_activity.cpp. */
public class KeyEvent {
    private final int action, code;
    public KeyEvent(int action, int code) { this.action = action; this.code = code; }
    public int getUnicodeChar(int meta) {
        if (code == 66) throw new IllegalStateException("no such key");
        if (code >= 29 && code <= 54) return ((meta & 1) != 0 ? 'A' : 'a') + code - 29;
        if (code == 77) return 0x1F600;
        if (code == 61) return 9;
        return code == 1000 ? 0x20AC : code == 67 ? 127 : code == 5 ? -3 : action * 0;
    }
}
