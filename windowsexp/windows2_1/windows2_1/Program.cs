using System;

public interface Shouzuoye
{
    void f();
}

public abstract class Person : Shouzuoye
{
    public abstract void f();
}

public class Teacher : Person
{
    public override void f()
    {
        Console.WriteLine("老师收作业");
    }
}

public class Student : Person
{
    public override void f()
    {
        Console.WriteLine("学委收作业");
    }
}

class Program
{
    public static void DoF(Shouzuoye obj)
    {
        obj.f();
    }

    static void Main()
    {
        Teacher teacher = new Teacher();
        Student student = new Student();
        Person person1 = new Teacher();
        Person person2 = new Student();
        DoF(teacher);
        DoF(student);
        DoF(person1);
        DoF(person2);
        Console.ReadKey();
    }
}