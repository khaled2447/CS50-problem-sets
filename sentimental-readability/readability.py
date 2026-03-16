from cs50 import get_string


def main():

    text = get_string("Text: ")

    words = count_words(text)
    sentences = count_sentences(text)
    letters = count_letters(text)

    L = 100.0 * letters / words
    S = 100.0 * sentences / words

    grade = 0.0588 * L - 0.296 * S - 15.8
    grade = round(grade)

    if grade < 1:
        print("Before Grade 1")
    elif grade > 15:
        print("Grade 16+")
    else:
        print(f"Grade {grade}")


def count_letters(text):
    counter = 0
    for c in text:
        if c.isalpha():
            counter += 1
    return counter


def count_words(text):
    counter = 0
    for c in text:
        if c == ' ':
            counter += 1
    return counter + 1


def count_sentences(text):
    total = 0
    for c in text:
        if c == '.' or c == '?' or c == '!':
            total += 1
    return total


main()
