# Before writing solutions to the following exercises,
# run the code in the accompanying file data_generator.py to generate the required data.
# match function. Find and print all records beginning with a date in YYYY/MM/DD format,
# followed by a space and a time whose minutes end in 0. If no matching records are found,
# print an appropriate message. Example: 2026/11/03 13:50:37...

import re

found = False
with open("re_data.in", "r") as file:
    for line in file:
        if re.match(r"\d{4}/\d{2}/\d{2} \d{2}:\d0:\d{2}", line):
            print(line)
            found = True
if found == False:
    print("No matching record was found")