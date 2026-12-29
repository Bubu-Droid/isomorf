#include "arguments.h"

#include <format>
#include <stdexcept>
#include <string>
#include <vector>

#include "helpers.h"

static bool checkAccepted(
    const std::string& name,
    const std::vector<std::string>& args,
    const std::string& expected
) {
  const Arguments a = parseArguments(args);
  const std::string actual = std::format(
      "{} {} size {}x{} page {} rotate {} scale {} offset {},{} background {},{},{}",
      a.input.string(),
      a.output.string(),
      a.sheetSize.width,
      a.sheetSize.height,
      a.page,
      a.placement.clockDeg,
      a.placement.scale,
      a.placement.offset.x,
      a.placement.offset.y,
      a.background.red,
      a.background.green,
      a.background.blue
  );
  return compareStrings(name, actual, expected);
}

static bool
checkRejected(const std::string& name, const std::vector<std::string>& args) {
  return throws<std::invalid_argument>(name, [&] { parseArguments(args); });
}

// a valid command followed by more arguments
static std::vector<std::string>
validWith(const std::vector<std::string>& more) {
  std::vector<std::string> args {
      "in.pdf",
      "out.pdf",
      "--size",
      "500x600",
      "--page",
      "3"
  };
  args.insert(args.end(), more.begin(), more.end());
  return args;
}

int main() {
  bool res1 = checkAccepted(
      "only required",
      validWith({}),
      "in.pdf out.pdf size 500x600 page 3 rotate 0 scale 1 offset 0,0 background 1,1,1"
  );
  bool res2 = checkAccepted(
      "all options",
      validWith(
          {"--rotate",
           "90",
           "--scale",
           "0.5",
           "--offset",
           "50,-50",
           "--background",
           "0.8,0.9,1"}
      ),
      "in.pdf out.pdf size 500x600 page 3 rotate 90 scale 0.5 offset 50,-50 background 0.8,0.9,1"
  );
  bool res3 = checkAccepted(
      "negative first",
      validWith({"--offset", "-20,10", "--rotate", "-45"}),
      "in.pdf out.pdf size 500x600 page 3 rotate -45 scale 1 offset -20,10 background 1,1,1"
  );

  bool res4 = checkRejected("no arguments", {});
  bool res5 = checkRejected("no output", {"in.pdf"});
  bool res6 = checkRejected(
      "no files",
      {"--size", "500x600", "--page", "3"}
  );
  bool res7 = checkRejected("no size", {"in.pdf", "out.pdf", "--page", "3"});
  bool res8 =
      checkRejected("no page", {"in.pdf", "out.pdf", "--size", "500x600"});

  bool res9 = checkRejected(
      "page zero",
      {"in.pdf", "out.pdf", "--size", "500x600", "--page", "0"}
  );
  bool res10 = checkRejected(
      "page not whole",
      {"in.pdf", "out.pdf", "--size", "500x600", "--page", "1.5"}
  );
  bool res11 = checkRejected(
      "one number for size",
      {"in.pdf", "out.pdf", "--size", "500", "--page", "3"}
  );
  bool res12 = checkRejected(
      "no height",
      {"in.pdf", "out.pdf", "--size", "500x", "--page", "3"}
  );

  bool res13 = checkRejected("unknown option", validWith({"--turn", "90"}));
  bool res14 = checkRejected("no value", validWith({"--rotate"}));
  bool res15 = checkRejected("page given twice", validWith({"--page", "4"}));
  bool res16 =
      checkRejected("letters after number", validWith({"--rotate", "90abc"}));
  bool res17 = checkRejected(
      "two numbers for background",
      validWith({"--background", "1,1"})
  );

  return !(
      (res1 && res2 && res3) && (res4 && res5 && res6 && res7 && res8)
      && (res9 && res10 && res11 && res12)
      && (res13 && res14 && res15 && res16 && res17)
  );
}
