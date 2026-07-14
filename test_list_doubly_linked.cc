#include <gtest/gtest.h>
#include "list_doubly_linked.h"

// --- Constructor and Size ---

TEST(List, SizeIsZero){
    ListDoublyLinked<int> l;
    ASSERT_EQ(l.Size(), 0u);
}

TEST(List, InsertIncreasesSize){
    ListDoublyLinked<int> l;
    l.Insert(10,0);
    ASSERT_EQ(l.Size(), 1u);
}

TEST(List, RemoveDecreasesSize){
    ListDoublyLinked<int> l;
    l.Insert(10,0);
    l.Insert(20,1);
    l.Insert(30,0);
    l.Remove(0);
    ASSERT_EQ(l.Size(), 2u);
}

// --- Insert/Get ---

TEST(List, InsertAtFrontReturnsCorrectValue){
    ListDoublyLinked<int> l;
    l.Insert(30,0);
    ASSERT_EQ(l.Get(0), 30);
}

TEST(List, InsertAtBackReturnsCorrectValue){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(2,1);
    l.Insert(3,2);
    ASSERT_EQ(l.Get(2), 3);
}

TEST(List, InsertMiddleShiftsElements){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(3,1);
    l.Insert(2,1);
    ASSERT_EQ(l.Get(2), 3);
}

TEST(List, InsertAtFrontShiftsElements){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(2,1);
    l.Insert(3,0);
    ASSERT_EQ(l.Get(0), 3);
}

TEST(List, OutOfRangeThrows){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    ASSERT_THROW(l.Get(1), std::out_of_range);
}

TEST(List, EmptyListThrows){
    ListDoublyLinked<int> l;
    ASSERT_THROW(l.Get(0), std::out_of_range);
}

// --- Find ---

TEST(List, FindReturnsIndex){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(2,1);
    l.Insert(3,2);
    ASSERT_EQ(l.Find(2), 1);
}

TEST(List, FindFirstElement){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(2,1);
    l.Insert(3,2);
    ASSERT_EQ(l.Find(1), 0);
}

TEST(List, FindLastElement){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(2,1);
    l.Insert(3,2);
    ASSERT_EQ(l.Find(3), 2);
}

TEST(List, FindReturnsNegativeOne){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(2,1);
    l.Insert(3,2);
    ASSERT_EQ(l.Find(4), -1);
}

TEST(List, FindOnEmptyReturnsNegativeOne){
    ListDoublyLinked<int> l;
    ASSERT_EQ(l.Find(4), -1);
}

TEST(List, FindDuplicateReturnsFirstIndex){
    ListDoublyLinked<int> l;
    l.Insert(1,0);
    l.Insert(1,1);
    ASSERT_EQ(l.Find(1), 0);
}

// --- Remove ---
TEST(List, RemoveFrontUpdatesGet) {
    ListDoublyLinked<int> l;
    l.Insert(1, 0);
    l.Insert(2, 1);
    l.Remove(0);
    ASSERT_EQ(l.Get(0), 2);
}

TEST(List, RemoveBackUpdatesSize) {
    ListDoublyLinked<int> l;
    l.Insert(1, 0);
    l.Insert(2, 1);
    l.Remove(1);
    ASSERT_EQ(l.Size(), 1u);
    ASSERT_EQ(l.Get(0), 1);
}

TEST(List, RemoveMiddleElementShiftsCorrectly) {
    ListDoublyLinked<int> l;
    l.Insert(1, 0);
    l.Insert(2, 1);
    l.Insert(3, 2);
    l.Remove(1);
    ASSERT_EQ(l.Get(0), 1);
    ASSERT_EQ(l.Get(1), 3);
}

TEST(List, RemoveOnlyElement) {
    ListDoublyLinked<int> l;
    l.Insert(42, 0);
    l.Remove(0);
    ASSERT_EQ(l.Size(), 0u);
}

TEST(List, RemoveOutOfRangeThrows) {
    ListDoublyLinked<int> l;
    l.Insert(1, 0);
    ASSERT_THROW(l.Remove(5), std::out_of_range);
}

TEST(List, RemoveThenFindReturnsNegativeOne) {
    ListDoublyLinked<int> l;
    l.Insert(10, 0);
    l.Remove(0);
    ASSERT_EQ(l.Find(10), -1);
}

// --- Copy Constructor / Assignment ---

TEST(List, CopyConstructorProducesEqualList) {
    ListDoublyLinked<int> original;
    original.Insert(1, 0);
    original.Insert(2, 1);
    original.Insert(3, 2);

    ListDoublyLinked<int> copy(original);
    ASSERT_EQ(copy.Size(), original.Size());
    for (unsigned int i = 0; i < original.Size(); i++)
        ASSERT_EQ(copy.Get(i), original.Get(i));
}

TEST(List, CopyConstructorIsDeepCopy) {
    ListDoublyLinked<int> original;
    original.Insert(1, 0);

    ListDoublyLinked<int> copy(original);
    copy.Insert(99, 1);

    ASSERT_EQ(original.Size(), 1u);
}

TEST(List, AssignmentOperatorProducesEqualList) {
    ListDoublyLinked<int> a;
    a.Insert(5, 0);
    a.Insert(10, 1);

    ListDoublyLinked<int> b;
    b = a;
    ASSERT_EQ(b.Size(), a.Size());
    ASSERT_EQ(b.Get(0), 5);
    ASSERT_EQ(b.Get(1), 10);
}

TEST(List, AssignmentOperatorIsDeepCopy) {
    ListDoublyLinked<int> a;
    a.Insert(5, 0);

    ListDoublyLinked<int> b;
    b = a;
    b.Remove(0);

    ASSERT_EQ(a.Size(), 1u);
}

TEST(List, SelfAssignmentIsSafe) {
    ListDoublyLinked<int> l;
    l.Insert(1, 0);
    l = l;
    ASSERT_EQ(l.Size(), 1u);
    ASSERT_EQ(l.Get(0), 1);
}

int main(int argc, char *argv[]) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
