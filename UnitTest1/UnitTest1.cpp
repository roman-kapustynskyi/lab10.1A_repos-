#include "pch.h"
#include "CppUnitTest.h"
#include <sstream>
#include "../PR10.1 A/FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestCountSatisfactory)
		{
			const int N = 3;
			Student p[N] = {
				{ "Іваненко", 1, KN, 3, 4, 3 },
				{ "Петренко", 2, INF, 5, 3, 4 },
				{ "Сидоренко", 1, ME, 3, 3, 5 }
			};

			int fiz = 0, mat = 0, inf = 0;
			CountSatisfactory(p, N, fiz, mat, inf);

			Assert::AreEqual(2, fiz);
			Assert::AreEqual(2, mat);
			Assert::AreEqual(1, inf);
		}

		TEST_METHOD(TestCountSatisfactoryNone)
		{
			const int N = 2;
			Student p[N] = {
				{ "Коваль", 1, FI, 5, 4, 5 },
				{ "Бондар", 3, TN, 4, 5, 4 }
			};

			int fiz = 0, mat = 0, inf = 0;
			CountSatisfactory(p, N, fiz, mat, inf);

			Assert::AreEqual(0, fiz);
			Assert::AreEqual(0, mat);
			Assert::AreEqual(0, inf);
		}

		TEST_METHOD(TestPrintGoodStudents)
		{
			const int N = 3;
			Student p[N] = {
				{ "Іваненко", 1, KN, 5, 4, 3 },
				{ "Петренко", 2, INF, 3, 5, 5 },
				{ "Сидоренко", 1, ME, 4, 5, 4 }
			};

			stringstream buffer;
			streambuf* old = cout.rdbuf(buffer.rdbuf());
			PrintGoodStudents(p, N);
			cout.rdbuf(old);

			string output = buffer.str();
			Assert::IsTrue(output.find("Іваненко") != string::npos);
			Assert::IsTrue(output.find("Сидоренко") != string::npos);
			Assert::IsTrue(output.find("Петренко") == string::npos);
		}
	};
}