import matplotlib.pyplot as plt
import numpy as np

data_series = ["./test_3_1/5e5_l/cli_0.txt"]
labels = ["Zad 1"]

for serie in data_series:
    clean_data = []
    with open(serie, "r") as fh:
        data = fh.readlines()
    for i in range(len(data)):
        data[i] = data[i].rstrip().split(", ")
        clean_data.append(int(data[i][3]))
    plt.title(labels[0])
    plt.hist(clean_data, bins=250)
    plt.show()