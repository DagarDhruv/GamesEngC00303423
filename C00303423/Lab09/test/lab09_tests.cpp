// Lab 09 - ISP on a game inventory
#include <gtest/gtest.h>
#include <string>
#include "inventory.hpp"

struct Row {
    std::string name;
    int         qty;
    int         weight;
    AddResult   expected;
    std::string label;
};

class ISPFixture : public ::testing::TestWithParam<Row> {
protected:
    Inventory inv;
    void SetUp() override { inv.clear(); }
};

TEST_P(ISPFixture, Behaves) {
    Row r = GetParam();
    EXPECT_EQ(inv.addItem(r.name, r.qty, r.weight), r.expected) << r.label;
}

// -------- Each Choice: one row per block per characteristic --------
// Non-target characteristics use valid base values (qty 500, weight 500)
// so each row isolates exactly one block.
INSTANTIATE_TEST_SUITE_P(EachChoice, ISPFixture, ::testing::Values(
    // name
    Row{ "",       10,  500,    AddResult::EMPTY_NAME,     "EC.name.empty"        },
    Row{ "   ",    10,  500,    AddResult::EMPTY_NAME,     "EC.name.whitespace"   },
    Row{ "a",      10,  500,    AddResult::OK,             "EC.name.single"       },
    Row{ "sword", 500,  500,    AddResult::OK,             "EC.name.normal"       },
    // qty
    Row{ "sword",  -1,  500,    AddResult::NEGATIVE_QTY,   "EC.qty.negative"      },
    Row{ "sword",   0,  500,    AddResult::NEGATIVE_QTY,   "EC.qty.zero"          },
    Row{ "sword", 500,  500,    AddResult::OK,             "EC.qty.mid"           },
    Row{ "sword", 999,  500,    AddResult::OK,             "EC.qty.999"           },
    Row{ "sword",2000,  500,    AddResult::QTY_TOO_LARGE,  "EC.qty.huge"          },
    // weight
    Row{ "sword", 500,   -5,    AddResult::OK,             "EC.weight.nonpositive"},
    Row{ "sword", 500, 50000,   AddResult::OK,             "EC.weight.mid"        },
    Row{ "sword", 500,100000,   AddResult::OK,             "EC.weight.boundary"   },
    Row{ "sword", 500,100001,   AddResult::TOO_HEAVY,      "EC.weight.boundary+1" },
    Row{ "sword", 500,200000,   AddResult::TOO_HEAVY,      "EC.weight.huge"       }
));

// -------- Pairwise (all pairs of blocks across name x qty x weight) --------
// 20 rows = full qty x weight cross (the biggest pair set, 20 pairs); names are
// assigned (qtyIdx + weightIdx) % 3, which also covers all 15 name x qty pairs
// and all 12 name x weight pairs.
// Precedence in addItem: name -> qty<=0 -> qty>=1000 -> weight>100000 -> OK.
INSTANTIATE_TEST_SUITE_P(Pairwise, ISPFixture, ::testing::Values(
    // qty = 0
    Row{ "",        0,     -1, AddResult::EMPTY_NAME,    "PW.E.q0.w-1"      },
    Row{ "a",       0,  50000, AddResult::NEGATIVE_QTY,  "PW.S.q0.w50k"     },
    Row{ "potion",  0, 100000, AddResult::NEGATIVE_QTY,  "PW.M.q0.w100k"    },
    Row{ "",        0, 150000, AddResult::EMPTY_NAME,    "PW.E.q0.w150k"    },
    // qty = 500
    Row{ "a",     500,     -1, AddResult::OK,            "PW.S.q500.w-1"    },
    Row{ "potion",500,  50000, AddResult::OK,            "PW.M.q500.w50k"   },
    Row{ "",      500, 100000, AddResult::EMPTY_NAME,    "PW.E.q500.w100k"  },
    Row{ "a",     500, 150000, AddResult::TOO_HEAVY,     "PW.S.q500.w150k"  },
    // qty = 999
    Row{ "potion",999,     -1, AddResult::OK,            "PW.M.q999.w-1"    },
    Row{ "",      999,  50000, AddResult::EMPTY_NAME,    "PW.E.q999.w50k"   },
    Row{ "a",     999, 100000, AddResult::OK,            "PW.S.q999.w100k"  },
    Row{ "potion",999, 150000, AddResult::TOO_HEAVY,     "PW.M.q999.w150k"  },
    // qty = 1000 (boundary - catches the faulty build)
    Row{ "",     1000,     -1, AddResult::EMPTY_NAME,    "PW.E.q1000.w-1"   },
    Row{ "a",    1000,  50000, AddResult::QTY_TOO_LARGE, "PW.S.q1000.w50k"  },
    Row{ "potion",1000,100000, AddResult::QTY_TOO_LARGE, "PW.M.q1000.w100k" },
    Row{ "",     1000, 150000, AddResult::EMPTY_NAME,    "PW.E.q1000.w150k" },
    // qty = 1500
    Row{ "a",    1500,     -1, AddResult::QTY_TOO_LARGE, "PW.S.q1500.w-1"   },
    Row{ "potion",1500, 50000, AddResult::QTY_TOO_LARGE, "PW.M.q1500.w50k"  },
    Row{ "",     1500, 100000, AddResult::EMPTY_NAME,    "PW.E.q1500.w100k" },
    Row{ "a",    1500, 150000, AddResult::QTY_TOO_LARGE, "PW.S.q1500.w150k" }
));