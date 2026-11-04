# Two commercial banks store information about customers using credit and debit services. 
# Customers have unique four-digit identifiers, and some use both banks.
# (1) Generate two sets of unique identifiers: Bank1 with 3,120 customers and Bank2 with 2,890 customers. 
# Example: Bank1={1006, 1050, 5004, 6034}; Bank2={3504, 1050, 4554, 6034}.
# (2) Use appropriate set operations to complete the following:
# (I) Find the number of customers who use both banks.
# (II) Find the number of customers who use only the first bank.
# (III) Using the results of your previous calculations, find and 
# print the total number of distinct customers registered with either bank. Do not use any functions defined for set in this step.

import random as rd

bank1 = set(rd.sample(range(1000,10000), 3120))
bank2 = set(rd.sample(range(1000,10000), 2890))


# I Customers who are in both banks
both = len(bank1 & bank2)

# II Customers who are only in the first bank
first = len(bank1 - bank2)

# III Distint customer count (Customer count in first + customer count in second - customers who are in both)
print(len(bank2)+len(bank1)-both)