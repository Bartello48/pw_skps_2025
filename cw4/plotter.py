import matplotlib.pyplot as plt
import numpy as np

files = [
    [
        "./test_3_1/5e5_l/cli_0.txt",
        "./test_3_1/5e5_l/cli_1.txt",
        "./test_3_1/5e5_l/cli_2.txt",
    ],
    [
        "./test_3_2/5e5_l/cli_0.txt",
        "./test_3_2/5e5_l/cli_1.txt",
        "./test_3_2/5e5_l/cli_2.txt",
    ],
    [
        "./test_3_3/75e4_l/cli_0.txt",
        "./test_3_3/75e4_l/cli_1.txt",
        "./test_3_3/75e4_l/cli_2.txt",
    ],
    [
        "./test_3_4/1e6_l/cli_0.txt"
    ],
    [
        "./test_5/war_1/cli_0.txt",
        "./test_5/war_1/cli_1.txt",
        "./test_5/war_1/cli_2.txt",
    ],
    [
        "./test_5/war_2/cli_0.txt",
        "./test_5/war_2/cli_1.txt",
        "./test_5/war_2/cli_2.txt",
    ],
]
labels = ["Wariant 1", "Wariant 2", "Wariant 3", "Wariant 4", "Zadanie 5 1 aktywne oczekiwanie", "Zadanie 5 wszystkie aktywne oczekiwanie"]
label = 0

for data_series in files:
    plt.clf()
    for serie in data_series:
        clean_data = []
        with open(serie, "r") as fh:
            data = fh.readlines()
        for i in range(len(data)):
            data[i] = data[i].rstrip().split(", ")
            clean_data.append(int(data[i][3]))
        plt.hist(clean_data, bins=150, range=[0, 256])
    plt.title(labels[label])
    plt.savefig(f"./{labels[label]}.png")
    label+=1
