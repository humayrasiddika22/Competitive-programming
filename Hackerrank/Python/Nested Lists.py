# Nested Lists

n=int(input())
my_list=[]
for i in range(n):
    name=input()
    point=float(input())
    my_list.append([name,point])
numbers = []
for item in my_list:
    num = item[1]
    if num not in numbers:
        numbers.append(num)
numbers.sort()
second_lowest = numbers[1]
name_list=[]
for item in my_list:
    if item[1] == second_lowest:
        name_list.append(item[0])
name_list.sort()
for i in range(len(name_list)):
    print(name_list[i])