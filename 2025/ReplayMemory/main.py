import ReplayMemory as replay
import numpy as np

rp=replay.ReplayMemory(10,5)

for i in range(10):
    rp.append(np.random.random(5))



rp.shuffle()
print(rp.batch(3))
print(rp.batch(6))
print(rp.batch(10))
