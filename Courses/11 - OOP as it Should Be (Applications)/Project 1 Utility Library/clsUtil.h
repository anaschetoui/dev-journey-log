#pragma once
#include <iostream>
#include <string>
#include "F://Documents/MyCodingJourney/Courses/10 - OOP as it Should Be (Concepts)/17 - Projects/P02 - Date Library Project/clsDate.h"

using namespace std;

class clsUtil
{

public:
    enum enCharType {
        SamallLetter = 1, CapitalLetter = 2,
        Digit = 3, MixChars = 4, SpecialCharacter = 5
    };

    static void  Srand()
    {

        srand((unsigned)time(NULL));
    }

    static  int RandomNumber(int From, int To)
    {


        return rand() % (To - From + 1) + From; ;
    }

    static char GetRandomCharacter(enCharType CharType)
    {


        if (CharType == MixChars)
        {

            CharType = (enCharType)RandomNumber(1, 3);

        }

        switch (CharType)
        {

        case enCharType::SamallLetter:
        {
            return char(RandomNumber(97, 122));
            break;
        }
        case enCharType::CapitalLetter:
        {
            return char(RandomNumber(65, 90));
            break;
        }
        case enCharType::SpecialCharacter:
        {
            return char(RandomNumber(33, 47));
            break;
        }
        case enCharType::Digit:
        {
            return char(RandomNumber(48, 57));
            break;
        }
    defualt:
        {
            return char(RandomNumber(65, 90));
            break;
        }
        }
    }

    static  string GenerateWord(enCharType CharType, short Length)

    {
        string Word;

        for (int i = 1; i <= Length; i++)

        {

            Word = Word + GetRandomCharacter(CharType);

        }
        return Word;
    }

    static string  GenerateKey(enCharType CharType = CapitalLetter)
    {

        string Key = "";


        Key = GenerateWord(CharType, 4) + "-";
        Key = Key + GenerateWord(CharType, 4) + "-";
        Key = Key + GenerateWord(CharType, 4) + "-";
        Key = Key + GenerateWord(CharType, 4);


        return Key;
    }

    static void GenerateKeys(short NumberOfKeys, enCharType CharType)
    {

        for (int i = 1; i <= NumberOfKeys; i++)

        {
            cout << "Key [" << i << "] : ";
            cout << GenerateKey(CharType) << endl;
        }

    }

    static void FillArrayWithRandomNumbers(int arr[100], int arrLength, int From, int To)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = RandomNumber(From, To);
    }

    static void FillArrayWithRandomWords(string arr[100], int arrLength, enCharType CharType, short Wordlength)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = GenerateWord(CharType, Wordlength);

    }

    static void FillArrayWithRandomKeys(string arr[100], int arrLength, enCharType CharType)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = GenerateKey(CharType);
    }

    static  void Swap(int& A, int& B)
    {
        int Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(double& A, double& B)
    {
        double Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(bool& A, bool& B)
    {
        bool Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(char& A, char& B)
    {
        char Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(string& A, string& B)
    {
        string Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(clsDate& A, clsDate& B)
    {
        clsDate::SwapDates(A, B);

    }

    static  void ShuffleArray(int arr[100], int arrLength)
    {

        for (int i = 0; i < arrLength; i++)
        {
            Swap(arr[RandomNumber(1, arrLength) - 1], arr[RandomNumber(1, arrLength) - 1]);
        }

    }

    static  void ShuffleArray(string arr[100], int arrLength)
    {

        for (int i = 0; i < arrLength; i++)
        {
            Swap(arr[RandomNumber(1, arrLength) - 1], arr[RandomNumber(1, arrLength) - 1]);
        }

    }

    static string  Tabs(short NumberOfTabs)
    {
        string t = "";

        for (int i = 1; i < NumberOfTabs; i++)
        {
            t = t + "\t";
            cout << t;
        }
        return t;

    }

    static string  EncryptText(string Text, short EncryptionKey)
    {

        for (int i = 0; i <= Text.length(); i++)
        {

            Text[i] = char((int)Text[i] + EncryptionKey);

        }

        return Text;

    }

    static string  DecryptText(string Text, short EncryptionKey)
    {

        for (int i = 0; i <= Text.length(); i++)
        {

            Text[i] = char((int)Text[i] - EncryptionKey);

        }
        return Text;

    }

    static string NumberToText(long long Number)
    {


        if (Number == 1)
            return "One";
        if (Number == 2)
            return "Two";
        if (Number == 3)
            return "Three";
        if (Number == 4)
            return "Four";
        if (Number == 5)
            return "Five";
        if (Number == 6)
            return "Six";
        if (Number == 7)
            return "Seven";
        if (Number == 8)
            return "Eight";
        if (Number == 9)
            return "Nine";
        if (Number == 10)
            return "Ten";
        if (Number == 11)
            return "Eleven";
        if (Number == 12)
            return "Twelve";
        if (Number == 13)
            return "Thirteen";
        if (Number == 14)
            return "Fourteen";
        if (Number == 15)
            return "Fifteen";
        if (Number == 16)
            return "Sixteen";
        if (Number == 17)
            return "Seventeen";
        if (Number == 18)
            return "Eighteen";
        if (Number == 19)
            return "Nineteen";
        if (Number == 20)
            return "Twenty";
        if (Number == 30)
            return "Thirty";
        if (Number == 40)
            return "Forty";
        if (Number == 50)
            return "Fifty";
        if (Number == 60)
            return "Sixty";
        if (Number == 70)
            return "Seventy";
        if (Number == 80)
            return "Eighty";
        if (Number == 90)
            return "Ninety";


        if (Number <= 99)
        {
            int Reminder = Number % 10;
            Number = (Number / 10) * 10;
            return NumberToText(Number) + " " + NumberToText(Reminder);
        }


        if (Number >= 100 && Number <= 999)
        {
            int Reminder = Number % 100;
            Number = Number / 100;

            if (Reminder == 0)
                return NumberToText(Number) + " Hundred";
            else
                return NumberToText(Number) + " Hundred " + NumberToText(Reminder);
        }

        if (Number >= 1000 && Number <= 999999)
        {
            int Reminder = Number % 1000;
            Number = Number / 1000;

            if (Reminder == 0)
                return NumberToText(Number) + " Thousand ";
            else
                return NumberToText(Number) + " Thousand " + NumberToText(Reminder);
        }

        if (Number >= 1000000 && Number <= 999999999)
        {
            int Reminder = Number % 1000000;
            Number = Number / 1000000;

            if (Reminder == 0)
                return NumberToText(Number) + " Million";
            else
                return NumberToText(Number) + " Million " + NumberToText(Reminder);
        }

        if (Number >= 1000000000 && Number <= 2147483647)
        {
            int Reminder = Number % 1000000000;
            Number = Number / 1000000000;

            if (Reminder == 0)
                return NumberToText(Number) + " Billion";
            else
                return NumberToText(Number) + " Billion " + NumberToText(Reminder);
        }

        else
            return "Are you crazy just 0 - 2147483647 --> int capacity"; // we can convert to long long and we get more capacity
    }

};

