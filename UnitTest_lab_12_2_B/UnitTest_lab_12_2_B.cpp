#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_12_2_B/lab_12_2_B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestlab122B
{
	TEST_CLASS(UnitTestlab122B)
	{
	public:
		
		TEST_METHOD(TestFindMinAverageMark)
{
	const char* fname = "test_min_avg.dat";
	ofstream fout(fname, ios::binary | ios::trunc);

	Student s1 = { "Petrenko", 2, COMP_SCIENCE, 5, 4, {} };
	s1.third.programming = 5;

	Student s2 = { "Kovalenko", 1, INFORMATICS, 3, 3, {} };
	s2.third.numMethods = 3;

	Student s3 = { "Bondar", 3, LABOR_TRAINING, 4, 4, {} };
	s3.third.pedagogy = 4;

	fout.write((char*)&s1, sizeof(Student));
	fout.write((char*)&s2, sizeof(Student));
	fout.write((char*)&s3, sizeof(Student));
	fout.close();

	double minAvg = 0.0;
	bool ok = FindMinAverageMark(fname, minAvg);

	remove(fname);

	Assert::IsTrue(ok);
	Assert::AreEqual(3.0, minAvg, 1e-9);
}

TEST_METHOD(TestCountSatisfactory)
{
	const char* fname = "test_count_sat.dat";
	ofstream fout(fname, ios::binary | ios::trunc);

	Student s1 = { "Ivanenko", 1, COMP_SCIENCE, 3, 4, {} };
	s1.third.programming = 3;

	Student s2 = { "Melnyk", 2, LABOR_TRAINING, 4, 3, {} };
	s2.third.pedagogy = 3;

	fout.write((char*)&s1, sizeof(Student));
	fout.write((char*)&s2, sizeof(Student));
	fout.close();

	int counts[SUBJECTS] = { 0 };
	bool ok = CountSatisfactory(fname, counts);

	remove(fname);

	Assert::IsTrue(ok);
	Assert::AreEqual(1, counts[0]);
	Assert::AreEqual(1, counts[1]);
	Assert::AreEqual(1, counts[2]);
	Assert::AreEqual(0, counts[3]);
	Assert::AreEqual(1, counts[4]);
}
	};
}
