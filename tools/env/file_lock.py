"""One exclusive lock per file between processes of one machine; the system drops it when the holder ends."""
import os


def try_lock(file):
    """Lock an open file without waiting. Returns False while another process holds it."""
    try:
        if os.name == "nt":
            import msvcrt
            file.seek(1 << 20)   # a byte past any text, so that others can still read what the holder wrote
            msvcrt.locking(file.fileno(), msvcrt.LK_NBLCK, 1)
        else:
            import fcntl
            fcntl.flock(file, fcntl.LOCK_EX | fcntl.LOCK_NB)
        return True
    except OSError:
        return False
