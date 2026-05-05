import numpy as np

class NeuralNetwork:
    def __init__(self, input_size, hidden_size, output_size):
        # 初始化神经网络的结构
        self.input_size = input_size
        self.hidden_size = hidden_size
        self.output_size = output_size

        # 初始化权重
        self.weights_input_hidden = np.random.randn(self.input_size, self.hidden_size)
        self.weights_hidden_output = np.random.randn(self.hidden_size, self.output_size)

        # 初始化偏置
        self.bias_hidden = np.zeros((1, self.hidden_size))
        self.bias_output = np.zeros((1, self.output_size))

    def sigmoid(self, x):
        # 定义 sigmoid 激活函数
        return 1 / (1 + np.exp(-x))

    def sigmoid_derivative(self, x):
        # 定义 sigmoid 函数的导数
        return x * (1 - x)

    def feedforward(self, X):
        # 前向传播
        # 输入层到隐藏层
        self.hidden_output = self.sigmoid(np.dot(X, self.weights_input_hidden)
                                          + self.bias_hidden)
        # 隐藏层到输出层
        self.output = self.sigmoid(np.dot(self.hidden_output,
                                          self.weights_hidden_output)
                                  + self.bias_output)
        return self.output

    def backpropagation(self, X, y, learning_rate):
        # 反向传播
        # 计算输出层误差
        output_error = y - self.output

        # 更新输出层权重和偏置
        self.weights_hidden_output += self.hidden_output.T.dot(output_error) * learning_rate
        self.bias_output += np.sum(output_error, axis=0, keepdims=True) * learning_rate

        # 计算隐藏层误差
        hidden_error = output_error.dot(self.weights_hidden_output.T) * self.sigmoid_derivative(self.hidden_output)

        # 更新隐藏层权重和偏置
        self.weights_input_hidden += X.T.dot(hidden_error) * learning_rate
        self.bias_hidden += np.sum(hidden_error, axis=0, keepdims=True) * learning_rate

    def train(self, X, y, epochs, learning_rate):
        # 训练神经网络
        for epoch in range(epochs):
            output = self.feedforward(X)
            self.backpropagation(X, y, learning_rate)
            if epoch % 1000 == 0:
                loss = np.mean(np.square(y - output))
                accuracy = self.calculate_accuracy(output, y)
                print(f"Epoch {epoch}, Loss: {loss:.8f}, Accuracy: {accuracy}%")

    def calculate_accuracy(self, output, y):
        # 计算准确率
        output_rounded = np.round(output)
        correct_predictions = np.sum(output_rounded == y)
        total_examples = y.shape[0]
        accuracy = (correct_predictions / total_examples) * 100
        return accuracy

# 肿瘤样本数据：平均半径、平均质地
X = np.array([
    [12.3, 4.56],
    [13.45, 3.67],
    [14.78, 7.89],
    [10.01, 5.43],
    [16.32, 8.76],
    [11.45, 6.78],
    [18.21, 9.54],
    [9.87, 2.34],
    [15.67, 7.89],
    [14.32, 5.67]
])

# 标签：0=良性，1=恶性
y = np.array([
    [0],
    [0],
    [1],
    [0],
    [1],
    [0],
    [1],
    [0],
    [1],
    [1]
])

input_size = 2
hidden_size = 6
output_size = 1
learning_rate = 0.005
epochs = 15000

nn = NeuralNetwork(input_size, hidden_size, output_size)
nn.train(X, y, epochs, learning_rate)

print("\n===== 模型评估 =====")
predictions = nn.feedforward(X)
acc = nn.calculate_accuracy(predictions, y)
print(f"训练集最终准确率：{acc}%")
print("预测结果（概率）：")
print(predictions)
print("预测类别（四舍五入）：")
print(np.round(predictions))
print("真实标签：")
print(y)
