# An online education platform studies the modules and courses selected by students.
# The feature pool contains 45 courses, denoted by {crs_1, crs_2,…}. 
# Examples include programming, databases, and cybersecurity. 
# Store the records in a dict, using student_id as the key (for example, S_0312) and a set of 5 to 20 distinct courses as the value. 
# Example value: {crs_1, crs_6, crs_14,…}.
# (1) Generate a dictionary containing records for 1,450 students.
# (2) Randomly select three students and calculate the pairwise similarity using the Szymkiewicz–Simpson coefficient. 
# For sets A and B, this is the size of the intersection divided by the smaller set size: |A ∩ B| / min(|A|, |B|). 
# Print the two students with the highest Szymkiewicz–Simpson coefficient.
# (3) Randomly select one of the students and find the other student in the dictionary with the smallest 
# Szymkiewicz–Simpson coefficient relative to the selected student.

import random as rd

# (1) Generate a dictionary containing records for 1,450 students.

courses = []
for i in range(1, 46):
    courses.append(f"crs_{i}")

students = {}
for i in range(1, 1451):
    student_id = f"S_{i:04d}"
    students[student_id] = set(rd.sample(courses, rd.randint(5, 20)))

# (2) Highest similarity between three randomly selected students.

selectedStudentID = rd.sample(list(students.keys()), 3)

highestSimilarity = -1
highestSimilarityStudents = ()

for i in range(3):
    for j in range(i+1, 3):
        A = students[selectedStudentID[i]]
        B = students[selectedStudentID[j]]
        
        similarity = len(A & B) / min(len(A), len(B))
        
        if similarity > highestSimilarity: 
            highestSimilarity = similarity
            highestSimilarityStudents = (selectedStudentID[i], selectedStudentID[j])

print(f"The students with the highest similarity are {highestSimilarityStudents} and their similarity is {highestSimilarity}")


# (3) Choosing a random student and their lowest similarity

randomStudent = rd.choice(list(students.keys()))

lowestSimilarity = 2
lowestSimilarityStudent = ""

for student in students: 
    if student != randomStudent:
        A = students[student]
        B = students[randomStudent]

        similarity = len(A & B) / min(len(A), len(B))

        if similarity < lowestSimilarity: 
            lowestSimilarity = similarity
            lowestSimilarityStudent = student
print(f"The randomly selected student {randomStudent} is the least similar to student {lowestSimilarityStudent} and their similarity is {lowestSimilarity}")