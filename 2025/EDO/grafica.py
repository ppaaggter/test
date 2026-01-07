import numpy as np
import pandas as pd
import matplotlib.pyplot as plt


df=pd.read_csv("resultados.csv")


plt.yscale("log")
plt.plot(df["t"],abs(df["y2"]-df["y2t"]))
plt.plot(df["t"],abs(df["y1"]-df["y1t"]))


plt.show()


plt.plot(df["t"],df["h"])

plt.show()

plt.yscale("log")
plt.plot(df["t"],df["atol"])
plt.plot(df["t"],df["rtol"])

plt.show()
