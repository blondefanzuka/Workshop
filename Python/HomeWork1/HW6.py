# Before writing solutions to the following exercises, 
# run the code in the accompanying file data_generator.py to generate the required data.
# findall function. Find all records referring to files in tar.gz format whose size (`size=`) exceeds 50,000. 
# Print the number of matching records. If none are found, print an appropriate message.

import re

count = 0

with open("re_data.in", "r") as file:
    for line in file:
        if re.findall(r"tar\.gz", line) and int(re.findall(r"size=(\d+)", line)[0]) > 50000: # findall returns a list which i had to acess and turn into an integer
            count += 1

if count == 0:
    print("No matching record found")
else:
    print(f"There were {count} records found")