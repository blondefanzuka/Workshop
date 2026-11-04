# A music streaming platform, similar to Spotify, studies its subscribers’ most popular genres and subgenres. 
# Select 850 subscribers, each with a unique identifier containing a three-digit numeric component, 
# such as L_305, and 50 music subgenres, each identified by a two-digit code such as Gen_18. 
# Store each activity record as a dict whose key is the entity identifier and whose value 
# is a list of the music subgenres listened to during one session. Each record contains at least 1 and at most 8 entries in this list. 
# Example: {L_305: [Gen_03, Gen_18, Gen_41]}.
# (1) Use appropriate functions from the random module to generate a list of 10,400 records representing activity at different times. 
# Example: [{L_305: [Gen_03, Gen_18, Gen_41]}, {L_612: [Gen_10, Gen_25]} ...].
# (2) Use defaultdict to group the records by entity identifier. For each entity, 
# count the unique music subgenres listened to over the study period.
# (3) Create a new dict mapping each item identifier to the number of distinct subscribers associated with it. 
# Print the identifier associated with the largest number of subscribers.

import random as rd
from collections import defaultdict

subscribers = []
for i in range(1, 851):
    subscribers.append(f"L_{i:03d}")

genres = []

for i in range(1, 51):
    genres.append(f"Gen_{i:02d}")

records = []

# (1) Generate 10400 activity records 

for i in range(10400):
    records.append({rd.choice(subscribers): rd.sample(genres, rd.randint(1, 8))})

# (2) Grouping records and counting how many unique genres which subscriber has

groups = defaultdict(set)

for record in records:
    for subscriber, genreList in record.items():
        for genre in genreList:
            groups[subscriber].add(genre)

genreCountsForEachSubscriber = {}

for subscriber in groups:
    genreCountsForEachSubscriber[subscriber] = len(groups[subscriber])

#print(genreCountsForEachSubscriber)

# (3) Count distinct subscribers for each genre and print the most popular genre

subscriberCountForeachGenre = {}

for genre in genres:
    subscriberCountForeachGenre[genre] = 0 # In case some genres have no subscribers

for subscriber in groups:
    for genre in groups[subscriber]:
        subscriberCountForeachGenre[genre] += 1

highestSubscriberCount = max(subscriberCountForeachGenre.values())
mostPopularGenres = [genre for genre, count in subscriberCountForeachGenre.items() if count == highestSubscriberCount]

print(f"The most popular genre is {mostPopularGenres} with {highestSubscriberCount} distinct subscribers")
