import numpy as np
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score
import matplotlib.pyplot as plt

data = [
    [7.2, 50, 1],
    [6.5, 60, 0],
    [8.3, 45, 1],
    [5.8, 70, 0],
    [7.0, 55, 1],
    [6.9, 58, 0],
    [8.5, 40, 1],
    [6.0, 65, 0],
    [7.8, 48, 1],
    [6.3, 62, 0],
    [7.1, 52, 1],
    [5.5, 75, 0],
    [8.0, 42, 1],
    [6.7, 57, 0],
    [7.4, 47, 1],
    [5.9, 68, 0],
    [7.3, 53, 1],
    [6.2, 63, 0],
    [8.1, 44, 1],
    [6.6, 59, 0]
]
data = np.array(data)

# 特征&标签
X = data[:, :2]   # 购买意愿得分 + 产品价格
y = data[:, 2]    # 是否购买

# 划分
X_train, X_test, y_train, y_test = train_test_split(
    X, y,
    test_size=0.2,
    random_state=23
)

#模型
model = LogisticRegression()
model.fit(X_train, y_train)

#输出数据
print("训练集：")
print(X_train)
print("\n测试集：")
print(X_test)
y_pred = model.predict(X_test)
print("\n预测结果：", y_pred)

#  准确率
accuracy = accuracy_score(y_test, y_pred)
print("预测准确率：{:.2f}%".format(accuracy * 100))

#画图
plt.figure(figsize=(8, 6))
plt.scatter(X_train[y_train == 0, 0], X_train[y_train == 0, 1], label="未购买")
plt.scatter(X_train[y_train == 1, 0], X_train[y_train == 1, 1], label="购买")
x_min, x_max = X[:, 0].min() - 1, X[:, 0].max() + 1
y_min, y_max = X[:, 1].min() - 5, X[:, 1].max() + 5
xx, yy = np.meshgrid(
    np.arange(x_min, x_max, 0.1),
    np.arange(y_min, y_max, 0.5)
)
Z = model.predict(np.c_[xx.ravel(), yy.ravel()])
Z = Z.reshape(xx.shape)
plt.contour(xx, yy, Z, alpha=0.5)
plt.xlabel("购买意愿得分")
plt.ylabel("产品价格")
plt.title("逻辑回归分类结果")
plt.legend()
plt.show()
