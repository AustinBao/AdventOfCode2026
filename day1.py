with open("day1_input.txt", "r") as file:
    nums = [int(line) for line in file.read().split()]

amounts = {}
for num in nums:
    if num in amounts:
        amounts[num] += 1
    else:
        amounts[num] = 1

# this code below does the same as the above section where we create amounts dictionary. Much simpler.
# from collections import Counter
# amounts = Counter(nums)

sorted_by_value = dict(sorted(amounts.items(), key=lambda item: item[1], reverse=True))
print(sorted_by_value)
