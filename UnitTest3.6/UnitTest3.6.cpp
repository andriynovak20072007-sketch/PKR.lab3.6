#include "pch.h"
#include "CppUnitTest.h"
#include "../PR3.6/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest36
{
	TEST_CLASS(UnitTest36)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            Elem* first = NULL;
            Elem* last = NULL;

            enqueue(first, last, "one");
            enqueue(first, last, "programming");
            enqueue(first, last, "cat");
            enqueue(first, last, "ai");
            enqueue(first, last, "computer");

            string shortestWord;
            string longestWord;
            int shortestNumber;
            int longestNumber;

            findShortestAndLongestWords(first, shortestWord,shortestNumber, longestWord, longestNumber);

            Assert::AreEqual(string("ai"), shortestWord);
            Assert::AreEqual(4, shortestNumber);
		}
	};
}
