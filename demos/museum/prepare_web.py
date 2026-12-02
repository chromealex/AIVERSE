"""Prepare the full museum with browser graphics budgets and original exhibits."""
import argparse
from pathlib import Path
from prepare_ios import prepare

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scene", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    prepare(args.scene, args.destination, keep_imported_humans=True)
