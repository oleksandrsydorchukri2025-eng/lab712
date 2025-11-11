#include "pch.h"
#include "CppUnitTest.h"
#include "../lab7.1(2)/lab7.1(2).cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab72
{
	TEST_CLASS(UnitTestLab72)
	{
	public:

		// --- Тестуємо функцію Create() ---
		TEST_METHOD(TestCreate)
		{
			const int rows = 4;
			const int cols = 5;
			const int Low = 8;
			const int High = 73;

			int** b = new int* [rows];
			for (int i = 0; i < rows; i++)
				b[i] = new int[cols];

			Create(b, rows, cols, Low, High);

			// Перевіряємо, що всі елементи в межах діапазону [Low; High]
			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					Assert::IsTrue(b[i][j] >= Low && b[i][j] <= High);

			for (int i = 0; i < rows; i++)
				delete[] b[i];
			delete[] b;
		}

		// --- Тестуємо функцію Calc() ---
		TEST_METHOD(TestCalc)
		{
			const int rows = 2;
			const int cols = 3;
			int** b = new int* [rows];
			for (int i = 0; i < rows; i++)
				b[i] = new int[cols];

			// Відомі значення (для перевірки критерію)
			// Критерій: парні або не кратні 8
			int values[2][3] = {
				{8, 9, 16},
				{7, 15, 24}
			};

			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					b[i][j] = values[i][j];

			int S = 0;
			int k = 0;
			Calc(b, rows, cols, S, k);

			// Усі елементи задовольняють умову (усі парні або не кратні 8)
			Assert::AreEqual(6, k);
			Assert::AreEqual(8 + 9 + 16 + 7 + 15 + 24, S);

			// Перевіряємо, що всі елементи замінено нулями
			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					Assert::AreEqual(0, b[i][j]);

			for (int i = 0; i < rows; i++)
				delete[] b[i];
			delete[] b;
		}

		// Тестуємо функцію Sort()
		TEST_METHOD(TestSort)
		{
			const int rows = 3;
			const int cols = 6;
			int** b = new int* [rows];
			for (int i = 0; i < rows; i++)
				b[i] = new int[cols];

			// Створюємо матрицю з відомими значеннями для перевірки ↑ ↓ ↓
			int data[3][6] = {
				{5, 10, 0, 1, 0, 0}, 
				{5, 20, 0, 3, 0, 0},  
				{4, 99, 0, 2, 0, 0}   
			};

			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					b[i][j] = data[i][j];

			Sort(b, rows, cols);

			Assert::AreEqual(4, b[0][0]);   // перший елемент — 4
			Assert::AreEqual(20, b[1][1]);  // потім рядок з 20 у другому стовпці
			Assert::AreEqual(10, b[2][1]);  // останній рядок з 10

			for (int i = 0; i < rows; i++)
				delete[] b[i];
			delete[] b;
		}
	};
}
