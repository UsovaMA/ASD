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