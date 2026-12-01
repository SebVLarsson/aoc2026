import re
TXT_FILE = "day1input.txt"

def open_file(path):
    return open(path, "r")
    
registry = {}
input = open_file(TXT_FILE).readlines()
for line in input:
    new_line = re.sub(r"\n", "", line)
    if new_line not in registry.keys():
        registry[new_line] = 1
    else:
        registry[new_line] += 1

# just use reverse=True for part1
sorted_registry = dict(sorted(registry.items(), key=lambda item: item[1]))
three = list(sorted_registry.keys())[:3]

sum = int(three[0]) * int(three[1]) * int(three[2])
print(sum)
