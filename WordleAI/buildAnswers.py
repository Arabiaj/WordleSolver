
file_path = "guessesList.txt"

with open(file_path, 'r') as file:
    guesses = file.read()

l = []
for word in guesses.split():
    print(word)

