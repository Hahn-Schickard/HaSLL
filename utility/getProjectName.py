import re
import os

current_file_loc = os.path.dirname(os.path.realpath(__file__))
root_dir = os.path.join(current_file_loc, "..")
file = open(os.path.join(root_dir, "CMakeLists.txt"), "r")
content = file.read()
name = re.search("set\(THIS (.*)\)", content).group(1)

print(name)
