import matplotlib.pyplot as plt

documents = [10, 20, 50, 100, 200]
brute_force = [375, 740, 1800, 3600, 7200]
efficient = [11, 22, 48, 95, 190]

plt.figure(figsize=(8, 5))

plt.plot(documents, brute_force, marker='o', label='Brute-Force')
plt.plot(documents, efficient, marker='o', label='Efficient')

plt.xlabel('Number of Documents (D)')
plt.ylabel('Execution Time (ms)')
plt.title('Brute-Force vs Efficient Algorithm')

plt.xticks(documents)
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.savefig("plot/plot.png")
plt.show()
