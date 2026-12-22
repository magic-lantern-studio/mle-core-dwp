// Tests of the Windows forms of a file name: a drive letter and backslashes.

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include "gtest/gtest.h"
#include <mle/Dwp.h>
#include <mle/DwpInclude.h>
#include <mle/DwpItem.h>
#include "libdwptest.h"

namespace {

const char *header = "#DWP 1.0 ascii\n";

// A workprint that includes a file by a relative name.
class DrivePathTest : public ::testing::Test {
  protected:
	std::filesystem::path dir;

	void SetUp() override {
		dir = std::filesystem::path(DWPTEST_TMP_DIR) / "drivepaths" /
			::testing::UnitTest::GetInstance()->current_test_info()->name();
		std::filesystem::create_directories(dir / "sub");
		ASSERT_TRUE(dir.has_root_name()) << "the path has no drive letter";
		write("sub/inner.dwp", "( ActorDef deep )\n");
		write("sub/outer.dwp", "( Include inner.dwp )\n");
	}
	void TearDown() override {
		std::error_code ec;
		std::filesystem::remove_all(dir, ec);
	}
	void write(const char *name, const std::string &body) {
		std::ofstream(dir / name) << header << body;
	}
	// The name of the item that the included file of the workprint holds.
	static std::string included(MleDwpItem *root) {
		MleDwpItem *include = root ? root->getFirstChild() : NULL;
		if (! include || ! include->getFirstChild())
			return "";
		return include->getFirstChild()->getName();
	}
	static std::string slashes(std::string s) {
		std::replace(s.begin(), s.end(), '\\', '/');
		return s;
	}
};

} // namespace

TEST_F(DrivePathTest, OpensADrivePathWithBackslashes) {
	std::string outer = std::filesystem::path(dir / "sub/outer.dwp").make_preferred().string();
	dwptest::WorkprintPtr root = dwptest::loadFile(outer);
	ASSERT_TRUE(root != NULL);
	EXPECT_EQ("deep", included(root.get()));
}

TEST_F(DrivePathTest, OpensADrivePathWithSlashes) {
	dwptest::WorkprintPtr root = dwptest::loadFile(slashes((dir / "sub/outer.dwp").string()));
	ASSERT_TRUE(root != NULL);
	EXPECT_EQ("deep", included(root.get()));
}

TEST_F(DrivePathTest, IncludesADrivePath) {
	std::string outer = slashes((dir / "sub/outer.dwp").string());
	dwptest::WorkprintPtr root = dwptest::loadString(
		std::string(header) + "( Include " + outer + " )\n");
	ASSERT_TRUE(root != NULL);
	MleDwpItem *top = root->getFirstChild();
	ASSERT_TRUE(top != NULL);
	EXPECT_EQ("deep", included(top));
	EXPECT_EQ(outer, std::string(((MleDwpInclude *)top)->getPath()));
}

TEST_F(DrivePathTest, ResolvesARelativeNameWithABackslash) {
	std::filesystem::path previous = std::filesystem::current_path();
	std::filesystem::current_path(dir);
	dwptest::WorkprintPtr root = dwptest::loadFile("sub\\outer.dwp");
	std::filesystem::current_path(previous);
	ASSERT_TRUE(root != NULL);
	EXPECT_EQ("deep", included(root.get()));
}
