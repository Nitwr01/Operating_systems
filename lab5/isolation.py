print("=== Without virtual memory ===")
ram = {}
ram[1024] = 4700            # Program 1 stores bank balance at address 1024
print("Program 1 saved balance:", ram[1024])
ram[1024] = 80210000        # Program 2 also uses address 1024
print("Program 1 reads again :", ram[1024], " <-- data corrupted!")

print()
print("=== With virtual memory ===")
ram = {}
map1 = {1024: 1}            # Program 1: virtual 1024 -> RAM address 1
map2 = {1024: 5}            # Program 2: virtual 1024 -> RAM address 5


def write(mapping, va, value):
    ram[mapping[va]] = value


def read(mapping, va):
    return ram[mapping[va]]


write(map1, 1024, 4700)
write(map2, 1024, 80210000)
print("Program 1 reads address 1024:", read(map1, 1024))
print("Program 2 reads address 1024:", read(map2, 1024))
print("Real RAM content            :", ram)

print()
print("=== Sharing on purpose ===")
map1[2048] = 9              # both programs map a page to RAM address 9
map2[3000] = 9
write(map1, 2048, "hello from program 1")
print("Program 2 reads shared data :", read(map2, 3000))
