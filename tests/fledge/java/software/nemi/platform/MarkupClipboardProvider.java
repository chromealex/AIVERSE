package software.nemi.platform;

/** Stands in for the class of MARKUP in tests/fledge/android_activity.cpp. */
public class MarkupClipboardProvider {
    public static boolean copyPng(android.content.Context context, byte[] png) {
        if (png.length == 5) throw new IllegalArgumentException("five");
        ((Game) context).say("png " + java.util.Arrays.hashCode(png));
        return png.length != 7;
    }
}
