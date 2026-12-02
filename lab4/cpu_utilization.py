# Lab04 Part C - CPU utilization = 1 - p^n
def cpu_utilization(p, n):
    return 1 - p ** n


cases = [
    ("Example 1 (lecture)", 0.4, 6),
    ("Example 2", 0.7, 3),
    ("Practice question 1", 0.25, 4),
    ("Practice question 2", 0.6, 5),
]

for name, p, n in cases:
    u = cpu_utilization(p, n)
    print(f"{name}: p = {p}, n = {n} -> U = 1 - {p}^{n} = {u:.6f} = {u * 100:.2f}%")
