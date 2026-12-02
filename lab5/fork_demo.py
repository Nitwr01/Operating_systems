import os

x = [100]
print(f"before fork: address of x = {hex(id(x))}, value = {x[0]}")

pid = os.fork()
if pid == 0:                                  # child process
    x[0] = 999
    print(f"CHILD  pid={os.getpid()}  address={hex(id(x))}  value={x[0]}")
else:                                         # parent process
    os.wait()
    print(f"PARENT pid={os.getpid()}  address={hex(id(x))}  value={x[0]}")
