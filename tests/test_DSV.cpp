#include "gtest/gtest.h"
#include "DSV.h"

TEST(DSVTest, EqualUnion) {
    DSV dsv(5);

    dsv.united(0, 1);
    dsv.united(2, 3);

    EXPECT_EQ(dsv.find(0), dsv.find(1));
    EXPECT_EQ(dsv.find(2), dsv.find(3));
    EXPECT_EQ(dsv.find(4), 4);
} 

TEST(DSVTest, NotEqualUnion) {
    DSV dsv(6);

    dsv.united(4, 5);
    dsv.united(1, 3);
    dsv.united(0, 2);

    EXPECT_NE(dsv.find(0), dsv.find(1));
    EXPECT_NE(dsv.find(2), dsv.find(4));
    EXPECT_NE(dsv.find(3), dsv.find(5));

}

TEST(DSVTest, Transitivnost) {
    DSV dsv(5);

    dsv.united(0, 1);
    dsv.united(1, 2);

    EXPECT_EQ(dsv.find(0), dsv.find(1));
    EXPECT_EQ(dsv.find(1), dsv.find(2));
    EXPECT_EQ(dsv.find(0), dsv.find(2));
}

TEST(DSVTest, BasicFind) {
    DSV dsv(3);

    EXPECT_EQ(dsv.find(0), 0);
    EXPECT_EQ(dsv.find(1), 1);
    EXPECT_EQ(dsv.find(2), 2);
}

TEST(DSVTest, ChainStructure) {
    DSV dsv(3);

    dsv.united(1, 0);
    dsv.united(2, 1);

    int root = dsv.find(0);
    EXPECT_EQ(dsv.find(1), root);
    EXPECT_EQ(dsv.find(2), root);
}

TEST(DSVTest, FindConsistency) {
    DSV dsv(4);

    dsv.united(0, 1);
    dsv.united(2, 3);

    int firstFind = dsv.find(0);
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(dsv.find(0), firstFind);
    }

    EXPECT_NE(dsv.find(0), dsv.find(2));
}