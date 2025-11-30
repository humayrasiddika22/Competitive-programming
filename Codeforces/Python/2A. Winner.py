# 2A. Winner

n = int(input())
rounds = []
for i in range(n):
    name, score = input().split()
    score = int(score)
    rounds.append((name, score))

totals = {}
for name, score in rounds:
    totals[name] = totals.get(name, 0) + score

max_score = max(totals.values())

running = {}
for name, score in rounds:
    running[name] = running.get(name, 0) + score

    if running[name] >= max_score and totals[name] == max_score:
        print(name)
        break
