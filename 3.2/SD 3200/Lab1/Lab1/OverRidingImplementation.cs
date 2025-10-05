using System;

namespace Lab1
{
    public class OverRidingImplementation : OverRiding
    {
        public void ImplementOverRiding()
        {
            int result = Sum(30, 20);

            Console.WriteLine("After OverRiding. " + result);
            Console.ReadLine();

            SaveRoll("20200204027");
            bool ValidOrNot = checkRoll("20200204027");
            Console.WriteLine(ValidOrNot);
            
        }

        public override void SaveRoll(string roll)
        {
            SavedRoll = roll;
            Console.WriteLine("Roll is saving here:" + SavedRoll);
        }
        public override bool checkRoll(string roll)
        {
            return string.Equals(roll, SavedRoll);
        }

        public override int Sum(int num1, int num2)
        {
            return num1 * num2;
        }
    }
}