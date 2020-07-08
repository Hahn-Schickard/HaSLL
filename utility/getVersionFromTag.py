import subprocess
import sys

try:
    label = subprocess.check_output(
        ["git", "describe", "--exact-match", "--abbrev=0"], stderr=subprocess.DEVNULL).strip()
    print(label)
except subprocess.CalledProcessError:
    sys.exit(1)
