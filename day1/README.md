Problem: From a list of ids in `day1_input.txt`, find the three most common ids and return the number that is the multiple of the three ids.
Answer: 261880080
Part 2: Do the same, but with the least common ids (where the ids actually exist).
Answer: 80366627

# Notes:
- Each line only contains digits and whitespace.
- Each id in the list is 3 digits long.

# Thoughts/Things to try later
- Try a more elegant way of reading the ids. Eg:
    ```
    if c is digit:
        num = (num*10)+c
    ```
- Finding the least and most common ids could be done with heaps. If done properly, each heap would only need k elements, where k is the number of most/least common ids we want (less that or equal to n).
