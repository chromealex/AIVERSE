package software.nemi.platform;

/** The methods of NemiActivity that the engine calls, for tests/fledge/android_activity.cpp: each writes down its arguments. */
public class Game extends android.content.Context {
    private final StringBuilder said = new StringBuilder();
    public int mood;   // changes the answers; 9 throws
    void say(String s) {
        said.append(s).append('\n');
        if (mood == 9) throw new RuntimeException(s);
    }
    public String take() {
        String out = said.toString();
        said.setLength(0);
        return out;
    }
    public void setMood(int m) { mood = m; }
    public void showTextInput(boolean show) { say("keyboard " + show); }
    public boolean ttsAvailable() { say("ttsAvailable"); return mood % 2 == 1; }
    public boolean ttsSpeak(String text, String language, boolean interrupt) { say("speak " + text + "|" + language + "|" + interrupt); return mood % 3 == 1; }
    public void ttsStop() { say("ttsStop"); }
    public boolean screenReaderActive() { say("reader"); return mood % 2 == 0; }
    public boolean pluginAvailable(String name) { say("plugin " + name); return name.length() % 2 == 0; }
    public void pluginCall(String name, String method, String arguments, long id) { say("call " + name + "." + method + "(" + arguments + ") " + id); }
    public String clipboardText() { say("paste"); return mood == 2 ? null : mood == 3 ? "" : "h\u00e9\u20ac \uD83D\uDE00 \uD83D \u0000."; }
    public void setClipboardText(String s) { say("copy " + s + " " + s.length()); }
    public boolean openUrl(String url) { say("open " + url); return mood % 2 == 1; }
    public int cameraPermission() { say("camera?"); return mood; }
    public void requestCamera() { say("camera!"); }
    public int microphonePermission() { say("microphone?"); return mood; }
    public void requestMicrophone() { say("microphone!"); }
    public int hapticPhone() { say("phone"); return mood % 3; }
    public boolean hapticPadAvailable(int device) { say("pad " + device); return device % 2 == 0; }
    public void hapticPad(int device, int ms, int level) { say("pad " + device + " " + ms + " " + level); }
    public void hapticPattern(long[] ms, int[] level) { say("pattern " + java.util.Arrays.toString(ms) + java.util.Arrays.toString(level)); }
    public void hapticCancel() { say("cancel"); }
}
