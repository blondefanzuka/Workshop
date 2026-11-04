# Write a code that calculates the sum of cubes of all numbers in the range [100, 800]
# that have at least one digit equal to 0.

total = 0

for num in range(100, 801):
    if '0' in str(num):
        total += num**3

print(total)
