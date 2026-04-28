#include "pch.h"
#include "CppUnitTest.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

enum Access { READ, WRITE, FORBIDDEN };
struct FileInfo {
    std::string name;
    double size;
    std::string date;
    Access access;
};
struct DNode {
    FileInfo data;
    DNode* next;
    DNode* prev;
};
struct SNode {
    FileInfo data;
    SNode* next;
};

SNode* filterForbidden(DNode* head, int& count) {
    SNode* sHead = nullptr;
    SNode* sTail = nullptr;
    count = 0;

    DNode* curr = head;
    while (curr) {
        if (curr->data.access == FORBIDDEN) {
            SNode* newNode = new SNode{ curr->data, nullptr };
            if (!sHead) sHead = sTail = newNode;
            else {
                sTail->next = newNode;
                sTail = newNode;
            }
            count++;
        }
        curr = curr->next;
    }
    return sHead;
}

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestFilterForbidden_Logic)
        {
            FileInfo f = { "secret.txt", 10.0, "2026-01-01", FORBIDDEN };
            DNode* head = new DNode{ f, nullptr, nullptr };
            int count = 0;

            SNode* result = filterForbidden(head, count);

            Assert::AreEqual(1, count);
            Assert::IsNotNull(result);
            Assert::AreEqual(std::string("secret.txt"), result->data.name);

            delete head;
            delete result;
        }

        TEST_METHOD(TestFilterForbidden_EmptyList_ReturnsNull)
        {
            DNode* head = nullptr;
            int count = 0;

            SNode* result = filterForbidden(head, count);

            Assert::IsNull(result);
            Assert::AreEqual(0, count);
        }
    };
}