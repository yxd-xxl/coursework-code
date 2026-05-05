# 导入需要用到的库
import numpy as np
import matplotlib.pyplot as plt
from sklearn.datasets import load_digits
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix
import seaborn as sns

# 加载手写数字数据集
digits = load_digits()
X = digits.data  # 特征数据
y = digits.target  # 标签数据

# 划分训练集和测试集，80%用于训练，20%用于测试
X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

# 数据标准化，提升逻辑回归的效果
scaler = StandardScaler()
X_train_scaled = scaler.fit_transform(X_train)  # 训练集拟合+转换
X_test_scaled = scaler.transform(X_test)  # 测试集直接转换

# 建立多元逻辑回归模型
model = LogisticRegression(max_iter=1000, random_state=42)

# 训练模型
model.fit(X_train_scaled, y_train)

# 在训练集上预测并计算准确率
y_train_pred = model.predict(X_train_scaled)
train_acc = accuracy_score(y_train, y_train_pred)
print("训练集准确率：", train_acc)

# 在测试集上预测并计算准确率
y_test_pred = model.predict(X_test_scaled)
test_acc = accuracy_score(y_test, y_test_pred)
print("测试集准确率：", test_acc)

# 输出分类报告，查看各类别的预测效果
print("\n测试集分类报告：")
print(classification_report(y_test, y_test_pred))

# 绘制混淆矩阵，直观展示分类情况
cm = confusion_matrix(y_test_pred, y_test)
plt.figure(figsize=(10, 8))
sns.heatmap(cm, annot=True, fmt='d', cmap='Blues')
plt.xlabel('预测值')
plt.ylabel('真实值')
plt.title('混淆矩阵')
plt.show()

# 展示预测错误的样本
error_idx = np.where(y_test_pred != y_test)[0]
plt.figure(figsize=(12, 6))
for i, idx in enumerate(error_idx[:8]):
    plt.subplot(2, 4, i+1)
    plt.imshow(X_test[idx].reshape(8, 8), cmap='gray')
    plt.title(f"真实:{y_test[idx]}, 预测:{y_test_pred[idx]}")
    plt.axis('off')
plt.show()

# 展示预测正确的样本
correct_idx = np.where(y_test_pred == y_test)[0]
plt.figure(figsize=(12, 6))
for i, idx in enumerate(correct_idx[:8]):
    plt.subplot(2, 4, i+1)
    plt.imshow(X_test[idx].reshape(8, 8), cmap='gray')
    plt.title(f"真实:{y_test[idx]}, 预测:{y_test_pred[idx]}")
    plt.axis('off')
plt.show()