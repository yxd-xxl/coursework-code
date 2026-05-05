using System;

// 定义委托，命名为 dingyue
public delegate void DingyueHandler(string message);

// 发布者：平台类
public class Pingtai
{
    // 声明事件，基于 dingyue 委托
    public event DingyueHandler DingyueEvent;

    // 推送方法：触发事件
    public void Push(string msg)
    {
        Console.WriteLine($"平台推送：{msg}");
        DingyueEvent?.Invoke(msg);
    }
}

// 订阅者：用户类
public class User
{
    public string Name { get; set; }

    public User(string name)
    {
        Name = name;
    }

    // 接收消息的方法
    public void Receive(string msg)
    {
        Console.WriteLine($"{Name} 收到：{msg}");
    }
}

class Program
{
    static void Main()
    {
        // 创建平台
        Pingtai pt = new Pingtai();

        // 创建用户
        User u1 = new User("张三");
        User u2 = new User("李四");

        // 用户订阅平台事件
        pt.DingyueEvent += u1.Receive;
        pt.DingyueEvent += u2.Receive;

        // 推送消息
        pt.Push("您的订阅有更新");
        pt.Push("您已订阅成功");

        Console.ReadKey();
    }
}