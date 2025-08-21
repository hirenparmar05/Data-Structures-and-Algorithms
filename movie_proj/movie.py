
def countWords(wordLookup, filename):
    wordcount = 0
    with open(filename, 'r') as file:
        for line in file:
            words = line.strip().split()
            for word in words:
                if word.lower() == wordLookup.lower():
                    wordcount += 1
    print(f'{wordLookup} appears {wordcount} times')

def averageScore(wordLookup, filename):
    scores = []
    with open(filename, 'r') as file:
        for line in file:
            if wordLookup.lower() in line.lower():
                sentence = line.strip().split()
                score = float(sentence[0])
                scores.append(score)
    if len(scores) > 0:
        averageScore = sum(scores) / len(scores)
        print(f'The average score for reviews containing the word {wordLookup} is {averageScore}')
    else:
        print(f'The word {wordLookup} does not appear in any reviews.')

def calculate_word_score(word, filename):
    total_score = 0
    count = 0
    with open(filename, 'r') as file:
        for line in file:
            score = int(line[0])
            review = line[2:].strip()
            if word.lower() in review.lower().split():
                total_score += score
                count += 1
    if count == 0:
        return None, 0
    else:
        return total_score / count, count

def averageFileScore(diff_file, filename):
    total_score = 0
    total_count = 0
    with open(diff_file, 'r') as word_file:
        for word in word_file:
            word = word.strip()
            average, count = calculate_word_score(word, filename)
            if average is not None:
                total_score += average * count
                total_count += count
    if total_count > 0:
        average = total_score / total_count
        sentiment = "positive" if average > 2.01 else "negative" if average < 1.99 else "neutral"
        print(f"The average score of words in the file is {average}")
        print(f"The overall sentiment of {diff_file} is {sentiment}") 
    else:
        print("No words from the file were found in the reviews.")

def find_best_and_worst_words(diff_file, filename):
    best = None
    worst = None
    best_score = float('-inf')
    worst_score = float('inf')
    with open(diff_file, 'r') as file:
        for word in file:
            word = word.strip()
            average_score, count = calculate_word_score(word, filename)
            if average_score is not None:
                if average_score > best_score:
                    best_score = average_score
                    best = word
                if average_score < worst_score:
                    worst_score = average_score
                    worst = word
    if best and worst:
        print(f"The most positive word is '{best}' with a score of {best_score}")
        print(f"The most negative word is '{worst}' with a score of {worst_score}")
    else:
        print("No words from the file were found in the reviews.")

def sort_words_into_files(diff_name, filename):
    with open('positive.txt', 'w') as pos_file, open('negative.txt', 'w') as neg_file:
        with open(diff_name, 'r') as word_file:
            for word in word_file:
                word = word.strip()
                average_score, count = calculate_word_score(word, filename)
                if average_score is not None:
                    if average_score > 2.1:
                        pos_file.write(word + '\n')
                    elif average_score < 1.9:
                        neg_file.write(word + '\n')
    print("Words have been sorted into positive.txt and negative.txt.")

def main():
    #filename = input("Enter movie review file name: ")
    filename = 'MovieReviewSentimentData.txt'
    while True:
        print("Menu:")
        print("1. Compute the average score of a word")
        print("2. Compute the average score of words in a file")
        print("3. Find the most positive and most negative words in a file")
        print("4. Sort words into positive.txt and negative.txt")
        print("5. Exit")
        
        choice = input("Enter your choice: ")
        
        if choice == '1':
            wordLookup = input("Enter a word: ")
            countWords(wordLookup, filename)
            averageScore(wordLookup, filename)
        
        elif choice == '2':
            word_file = input("Enter the name of the file containing words: ")
            averageFileScore(word_file, filename)

        elif choice == '3':
            word_file = input("Enter the name of the file containing words: ")
            find_best_and_worst_words(word_file, filename)
        
        elif choice == '4':
            word_file = input("Enter the name of the file containing words: ")
            sort_words_into_files(word_file, filename)
        
        elif choice == '5':
            print("Exiting the program.")
            break
        
        else:
            print("Invalid choice. Please try again.")

if __name__ == "__main__":
    main()