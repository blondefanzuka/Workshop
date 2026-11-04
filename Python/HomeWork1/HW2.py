# Write a program that determines whether a given integer N, entered by the user,
# represents the difference between two squares
# (N = x² – y², where x and y are positive integers).

N = int(input("Enter an integer number: "))

found = False
# N = x² – y² = (x - y)(x + y), where for N != 0 we get x + y <= abs(N).
# That's why we use abs(N) + 2 to also handle N = 0 (x = y = 1).

for x in range(1, abs(N)+2):
    for y in range(1, abs(N)+2):
        if (x-y)*(x+y) == N:
         found = True
         print(f"The number {N} is the difference betweeen the squares of {x} and {y}")
         break
    if found == True:
        break
if found == False:
    print(f"The number {N} can't be represented as a difference of two squares")
