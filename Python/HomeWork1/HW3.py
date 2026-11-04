# Write a program that checks whether three points -
# with coordinates (x1, y1), (x2, y2) and (x3, y3) entered by the user
# through the keyboard - lie on one straight line.
# Otherwise, calculate the area of the triangle they formed.

x1 = float(input("Enter the coordinate of x1: "))
y1 = float(input("Enter the coordinate of y1: "))

x2 = float(input("Enter the coordinate of x2: "))
y2 = float(input("Enter the coordinate of y2: "))

x3 = float(input("Enter the coordinate of x3: "))
y3 = float(input("Enter the coordinate of y3: "))

area = abs(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) * 0.5 # Using the shoelace formula

if area == 0: # If the area is 0 then they lie on one line
    print("The three given points lie on a straight line")
else:
    print(f"The area of a triangle formed by the given points is {area}")