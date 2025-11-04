#include <catch2/catch_all.hpp>
#include <vector>

TEST_CASE("Vector operations", "[vector]")
{
  std::vector<int> v; // common setup for all sections.

  SECTION("Adding elements increases size")
  {
    v.push_back(1);
    v.push_back(2);
    REQUIRE(v.size() == 2);
  }

  SECTION("Clearing elements results in empty vector")
  {
    v.push_back(1); // setup specific to this section.
    v.clear();
    REQUIRE(v.empty());
  }

  SECTION("Resizing changes size and potentially capacity")
  {
    v.resize(5);
    REQUIRE(v.size() == 5);

    // capacity might be greater than or equal to 5.
    REQUIRE(v.capacity() >=5);

    SECTION("Resizing to zero empties the vector") // Nested SECTION
    {
      v.resize(0);
      REQUIRE(v.empty());
    }
  }
}
