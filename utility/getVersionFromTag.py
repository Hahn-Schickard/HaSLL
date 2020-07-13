import subprocess
import sys


def getVersionFromTag():
    return subprocess.check_output(
        ["git", "describe", "--exact-match", "--abbrev=0"], stderr=subprocess.DEVNULL).strip()


if __name__ == "__main__":
    try:
        print(getVersionFromTag)
    except subprocess.CalledProcessError:
        sys.exit(1)
