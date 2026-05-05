import numpy as np
import matplotlib.pyplot as plt
import random
from sklearn.datasets import load_digits
from sklearn.metrics import accuracy_score, confusion_matrix
from sklearn.model_selection import train_test_split
from sklearn.neural_network import MLPClassifier
from sklearn.metrics import accuracy_score

# 固定随机种子
np.random.seed(23)

# 1. 加载 MNIST 数据集
print("正在加载数据集...")
digits = load_digits()
X, y = digits.data, digits.target

# 2. 数据预处理
X = X / 16.0  # 归一化

# 3. 划分训练集 / 测试集
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=23
)

# 4. 构建神经网络
# 隐藏层 3 层：40, 50, 30
# 迭代次数：15000
# 学习率：0.03
mlp = MLPClassifier(
    hidden_layer_sizes=(40, 50, 30),
    max_iter=15000,
    learning_rate_init=0.03,
    random_state=23,
    verbose=True
)


# 5. 训练模型
print("开始训练...")
mlp.fit(X_train, y_train)

# 6. 测试与评估
y_train_pred = mlp.predict(X_train)
y_test_pred = mlp.predict(X_test)

train_acc = accuracy_score(y_train, y_train_pred)
test_acc = accuracy_score(y_test, y_test_pred)

print(f"训练集准确率: {train_acc:.4f}")
print(f"测试集准确率: {test_acc:.4f}")
print(f"实际迭代次数: {mlp.n_iter_}")
print(f"最终损失值: {mlp.loss_:.4f}")

# 获取每次迭代的损失值
loss_curve = mlp.loss_curve_

# 绘图
#损失率
plt.figure(figsize=(10, 6))  # 设置画布大小，更美观
plt.plot(loss_curve, color='#2E86AB', linewidth=2)  # 蓝色曲线，加粗
plt.title('Training Loss Curve', fontsize=16, fontweight='bold')
plt.xlabel('Iterations', fontsize=14)
plt.ylabel('Loss', fontsize=14)
plt.grid(True, linestyle='--', alpha=0.7)  # 添加网格线，更清晰
plt.tick_params(axis='both', labelsize=12)
plt.show()

#混淆矩阵
cm = confusion_matrix(y_test, y_test_pred)
plt.figure(figsize=(8, 6))
plt.imshow(cm, cmap="Blues")
plt.colorbar()
plt.title("Confusion Matrix", fontsize=14)
plt.xlabel("Predicted Label")
plt.ylabel("True Label")
for i in range(cm.shape[0]):
    for j in range(cm.shape[1]):
        plt.text(j, i, cm[i, j],
                 ha="center",
                 va="center",
                 color="black",
                 fontsize=8)

plt.xticks(range(10))
plt.yticks(range(10))
plt.tight_layout()
plt.show()

#手写数字分类器
num_samples = 12
indices = random.sample(range(len(X_test)), num_samples)

plt.figure(figsize=(12, 8))

for i, idx in enumerate(indices):
    image = X_test[idx].reshape(8, 8)
    true_label = y_test[idx]
    pred_label = mlp.predict([X_test[idx]])[0]

    plt.subplot(3, 4, i + 1)
    plt.imshow(image, cmap="gray")

    color = "green" if pred_label == true_label else "red"
    plt.title(f"P:{pred_label} / T:{true_label}", color=color)

    plt.axis("off")

plt.suptitle("Handwritten Digit Recognition Results", fontsize=14)
plt.tight_layout()
plt.show()