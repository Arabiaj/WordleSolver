from wordfreq import word_frequency
import inflect

p = inflect.engine()
file_path = "guesses.txt"

MIN_FREQUENCY = 0.0000001
PLURALS = False
PREVIOUS_WORDLE_ANSWERS = True

with open(file_path, 'r') as file:
    guesses = file.read()
c = 1
l = []
a = []

plural = "false"
for word in guesses.split():
    if not p.singular_noun(word): plural = "false"
    else: plural = "true"
    if word[3] == "s" and word[4] == "s": plural = "false"
    l.append([word, c, plural, word_frequency(word, 'en')])
    if word_frequency(word, 'en') > MIN_FREQUENCY:
        if not PLURALS and plural == "false":
            a.append(word)
        elif PLURALS:
            a.append(word)
    c += 1
with open("guessesList.txt", 'w') as file:
    for row in l:
        file.write(row[0] + " " + str(row[1]) + " " + str(row[2]) + " " + str(row[3]) + "\n")
with open("answers.txt", 'w') as file:
    for word in a:
        file.write(word + "\n")


