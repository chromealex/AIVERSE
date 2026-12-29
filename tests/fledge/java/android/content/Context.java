package android.content;

/** Stands in for Android's class in tests/fledge/android_activity.cpp. */
public class Context {
    public ClassLoader getClassLoader() { return Context.class.getClassLoader(); }
}
