"""Where the C++ to translate is and where the work of the translator goes."""
import os
from pathlib import Path

ROOT = os.environ.get("NEMI_OLD", str(Path(__file__).resolve().parents[3])).rstrip("/") + "/"
WORK = os.environ.get("NEMI_TRANSLATOR_WORK", "translator-work")
