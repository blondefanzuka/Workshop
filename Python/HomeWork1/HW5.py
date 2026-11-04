# Before writing solutions to the following exercises, 
# run the code in the accompanying file data_generator.py to generate the required data.
# search function. Find and print all records in which `code=` 
# is followed by a three-digit value beginning with 4 and `time=` 
# is followed by a number containing at least three digits. 
# If no matching records are found, print an appropriate message.
# Example: ...code=429 time=850ms

import re

found = False

with open("re_data.in", "r") as file:
    for line in file:
        if re.search(r"code=4\d{2} time=\d{3,}", line):
            print(line)
            found = True
if found == False:
    print("No matching record found")