from sklearn.linear_model import LinearRegression
import numpy as np

# 输入特征
X = np.array([
    [5, 500, 50],
    [3, 300, 40],
    [6, 600, 55],
    [4, 400, 45],
    [7, 700, 60]
])

# 输出目标
y = np.array([75, 65, 80, 70, 85])

# 建立模型
model = LinearRegression()

# 训练
model.fit(X, y)

# 输出参数
print("模型系数:", model.coef_)
print("模型截距:", model.intercept_)

# 预测
new_data = np.array([[8, 700, 65]])
pred = model.predict(new_data)

print("预测成绩:", pred)