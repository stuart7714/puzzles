#include <algorithm>
#include <array>
#include <cassert>
#include <format>
#include <iostream>
#include <optional>
#include <queue>
#include <set>
#include <stack>
#include <unordered_map>

//
// https://leetcode.com/problems/two-sum/description/
//

using vec_diff_type = std::vector<int>::difference_type;

std::optional<std::pair<vec_diff_type, vec_diff_type>> TwoSum(const std::vector<int>& nums, int target)
{
	for (auto outerIt = nums.begin(); outerIt != nums.end(); ++outerIt)
	{
		for (auto innerIt = outerIt + 1; innerIt != nums.end(); ++innerIt)
		{
			if (*outerIt + *innerIt == target)
			{
				return std::pair<vec_diff_type, vec_diff_type>{
					std::distance(nums.begin(), outerIt),
					std::distance(nums.begin(), innerIt)
				};
			}
		}
	}
	return {};
}

void PrintTwoSum(const std::vector<int>& nums, int target)
{
	auto pair = TwoSum(nums, target);
	if (pair)
	{
		std::cout << std::format("[{},{}]", pair->first, pair->second) << std::endl;
	}
	else
	{
		std::cout << "Unable to find sum\n";
	}
}

//
// https://leetcode.com/problems/add-two-numbers/description/
//

std::queue<int> AddTwoNumbers(std::queue<int>& l1, std::queue<int>& l2)
{
	auto pop = [](std::queue<int>& l)
	{
		if (l.empty())
		{
			return 0;
		}
		else
		{
			int val = l.front();
			l.pop();
			return val;
		}
	};

	std::queue<int> result;

	int val1 = pop(l1);
	int val2 = pop(l2);
	int carry = 0;
	while (val1 || val2 || carry)
	{
		int total = val1 + val2 + carry;
		if (total > 9)
		{
			carry = total / 10;
			result.push(total % 10);
		}
		else
		{
			result.push(total);
			carry = 0;
		}
		val1 = pop(l1);
		val2 = pop(l2);
	}

	return result;
}

void PrintAddTwoNumbers(std::queue<int>& l1, std::queue<int>& l2)
{
	std::queue<int> result = AddTwoNumbers(l1, l2);
	
	std::string resultString = "[";
	if (!result.empty())
	{
		int value = result.front();
		result.pop();
		resultString += std::format("{}", value);
		while (!result.empty())
		{
			int value = result.front();
			result.pop();
			resultString += std::format(",{}", value);
		}
	}
	resultString += "]";
	std::cout << resultString << "\n";
}

//
// https://leetcode.com/problems/longest-substring-without-repeating-characters/
//

int LengthOfLongestSubstring(const std::string& input)
{
	// Use sliding window.
	int start = 0;
	int end = 0;
	int longestLength = 0;

	while (end < input.size())
	{
		// Find if there are any duplicate characters.
		std::set<char> charSet;
		for (int charIdx = start; charIdx <= end; charIdx++)
		{
			charSet.insert(input[charIdx]);
		}
		int length = end - start + 1;
		if (charSet.size() == length)
		{
			// We have a new window which does not contain duplicate characters.
			longestLength = length;
		}
		else
		{
			// There are duplicate characters so move the sliding window and try again.
			start++;
		}
		end++;
	}

	return longestLength;
}

//
// https://leetcode.com/problems/zigzag-conversion/
//

std::string Convert(const std::string& s, int numRows)
{
	std::vector<std::string> rowStrings(numRows);

	int rowIdx = 0;
	bool inc = true;
	for (char c : s)
	{
		rowStrings[rowIdx].push_back(c);
		if (inc)
		{
			rowIdx++;
			if (rowIdx == numRows - 1)
			{
				inc = false;
			}
		}
		else
		{
			rowIdx--;
			if (rowIdx == 0)
			{
				inc = true;
			}
		}
	}

	std::string result;
	result.reserve(s.size());

	for (const std::string& rowString : rowStrings)
	{
		result.append(rowString);
	}

	return result;
}

//
// https://leetcode.com/problems/reverse-integer/
//

int Reverse(int x)
{
	int result = 0;
	while (x)
	{
		int digit = x % 10;
		if (result > INT_MAX / 10 ||
			(result == INT_MAX / 10 && digit > INT_MAX % 10))
		{
			return 0;
		}
		if (result < INT_MIN / 10 ||
			(result == INT_MIN / 10 && digit < INT_MIN % 10))
		{
			return 0;
		}

		result = result * 10 + digit;
		x /= 10;
	}
	return result;
}

//
// https://leetcode.com/problems/container-with-most-water/
//

int MaxArea(const std::vector<int>& height)
{
	int maxArea = 0;
	for (auto left = height.begin(); left != height.end() - 1; ++left)
	{
		for (auto right = left + 1; right != height.end(); ++right)
		{
			int area = static_cast<int>(std::distance(left, right)) * std::min(*left, *right);
			if (area > maxArea)
			{
				maxArea = area;
			}
		}
	}
	return maxArea;
}

//
// https://leetcode.com/problems/integer-to-roman/
//

std::string IntToRoman(int num)
{
	std::string result;

	static std::array<std::pair<int, std::string>, 13> numerals = { {
		{ 1000, "M" },
		{ 900, "CM" },
		{ 500, "D" },
		{ 400, "CD" },
		{ 100, "C" },
		{ 90, "XC" },
		{ 50, "L" },
		{ 40, "XL" },
		{ 10, "X" },
		{ 9, "IX" },
		{ 5, "V" },
		{ 4, "IV" },
		{ 1, "I" }
	} };

	for (const auto& [v, s] : numerals)
	{
		while (num >= v)
		{
			result += s;
			num -= v;
		}
	}

	return result;
}

//
// https://leetcode.com/problems/roman-to-integer/
//

int RomanToInt(const std::string& s)
{
	int result = 0;

	static std::array<std::pair<std::string, int>, 13> numerals = { {
		{ "M", 1000 },
		{ "CM", 900 },
		{ "D", 500 },
		{ "CD", 400 },
		{ "C", 100 },
		{ "XC", 90 },
		{ "L", 50 },
		{ "XL", 40 },
		{ "X", 10 },
		{ "IX", 9 },
		{ "V", 5 },
		{ "IV", 4 },
		{ "I", 1 }
	} };

	std::string::size_type location = 0;
	for (const auto& [num, value] : numerals)
	{
		while (s.find(num, location) == location)
		{
			result += value;
			location += num.length();
		}
	}

	return result;
}

//
// https://leetcode.com/problems/longest-common-prefix/
//

std::string LongestCommonPrefix(const std::vector<std::string>& strs)
{
	std::vector<std::pair<std::string::const_iterator, std::string::const_iterator>> charIts;
	charIts.reserve(strs.size());

	for (const std::string& str : strs)
	{
		charIts.push_back({ str.cbegin(), str.cend() });
	}

	auto sameChar = [&charIts]() -> std::optional<char>
	{
		if (charIts.empty())
		{
			return {};
		}

		if (std::any_of(charIts.begin(), charIts.end(), [](const auto& charIt) { return charIt.first == charIt.second; }))
		{
			return {};
		}

		char c = *charIts[0].first;
		for (auto& [it, _] : charIts)
		{
			if (*it != c)
			{
				return {};
			}
			++it;
		}
		return c;
	};

	std::string prefix;

	while (std::optional<char> c = sameChar())
	{
		prefix.push_back(*c);
	}

	return prefix;
}

//
// https://leetcode.com/problems/3sum/
//

std::vector<std::vector<int>> ThreeSum(const std::vector<int>& nums)
{
	std::set<std::vector<int>> results;

	for (int i = 0; i < nums.size(); i++)
	{
		for (int j = i + 1; j < nums.size(); j++)
		{
			for (int k = j + 1; k < nums.size(); k++)
			{
				if (nums[i] + nums[j] + nums[k] == 0)
				{
					std::vector<int> triplet = { nums[i], nums[j], nums[k] };
					std::sort(triplet.begin(), triplet.end());
					results.insert(triplet);
				}
			}
		}
	}

	return { results.begin(), results.end() };
}

//
// https://leetcode.com/problems/3sum-closest/
//

int ThreeSumClosest(const std::vector<int>& nums, int target)
{
	int bestTotal = 0;
	int bestDiff = INT_MAX;

	for (int i = 0; i < nums.size(); i++)
	{
		for (int j = i + 1; j < nums.size(); j++)
		{
			for (int k = j + 1; k < nums.size(); k++)
			{
				int total = nums[i] + nums[j] + nums[k];
				int diff = std::abs(total - target);
				if (diff < bestDiff)
				{
					bestTotal = total;
					bestDiff = diff;
				}
			}
		}
	}

	return bestTotal;
}

//
// https://leetcode.com/problems/letter-combinations-of-a-phone-number/
//

std::vector<std::string> LetterCombinationsRecursive(const std::string& digits)
{
	static std::unordered_map<char, std::vector<char>> telephone =
	{
		{ '2', std::vector<char>({'a', 'b', 'c'}) },
		{ '3', std::vector<char>({'d', 'e', 'f'}) },
		{ '4', std::vector<char>({'g', 'h', 'i'}) },
		{ '5', std::vector<char>({'j', 'k', 'l'}) },
		{ '6', std::vector<char>({'m', 'n', 'o'}) },
		{ '7', std::vector<char>({'p', 'q', 'r', 's'}) },
		{ '8', std::vector<char>({'t', 'u', 'v'}) },
		{ '9', std::vector<char>({'w', 'x', 'y', 'z'}) }
	};

	std::vector<std::string> result;

	char digit = digits.front();
	std::string headless = digits.substr(1);
	if (headless.empty())
	{
		const std::vector<char>& letters = telephone.find(digit)->second;
		for (char letter : letters)
		{
			result.push_back(std::string({ letter }));
		}
	}
	else
	{
		std::vector<std::string> combinations = LetterCombinationsRecursive(headless);
		const std::vector<char>& letters = telephone.find(digit)->second;
		for (char letter : letters)
		{
			for (const std::string& combination : combinations)
			{
				result.push_back(std::string({ letter }) + combination);
			}
		}
	}

	return result;
}

std::vector<std::string> LetterCombinations(const std::string& digits)
{
	std::vector<std::string> result = LetterCombinationsRecursive(digits);
	std::sort(result.begin(), result.end());
	return result;
}

//
// https://leetcode.com/problems/valid-parentheses/
//

bool IsValid(const std::string& s)
{
	std::stack<char> brackets;

	for (char c : s)
	{
		switch (c)
		{
			case ')':
			{
				if (brackets.top() != '(')
				{
					return false;
				}
				brackets.pop();
			}
			break;
			case ']':
			{
				if (brackets.top() != '[')
				{
					return false;
				}
				brackets.pop();
			}
			break;
			case '}':
			{
				if (brackets.top() != '{')
				{
					return false;
				}
				brackets.pop();
			}
			break;
			default:
			{
				brackets.push(c);
			}
			break;
		}
	}

	return brackets.empty();
}

int main(int argc, char* argv[])
{
	PrintTwoSum({ 2, 7, 11, 15 }, 9);
	PrintTwoSum({ 3, 2, 4 }, 6);

	std::vector<int> v1 = { 2, 4, 3 };
	std::queue<int> q1;
	std::ranges::for_each(v1, [&q1](int v) { q1.push(v); });
	std::vector<int> v2 = { 5, 6, 4 };
	std::queue<int> q2;
	std::ranges::for_each(v2, [&q2](int v) { q2.push(v); });
	PrintAddTwoNumbers(q1, q2);

	int l1 = LengthOfLongestSubstring("abcabcbb");
	assert(l1 == 3);
	int l2 = LengthOfLongestSubstring("bbbbb");
	assert(l2 == 1);
	int l3 = LengthOfLongestSubstring("pwwkew");
	assert(l3 == 3);

	std::string c1 = Convert("PAYPALISHIRING", 3);
	assert(c1 == "PAHNAPLSIIGYIR");
	std::string c2 = Convert("PAYPALISHIRING", 4);
	assert(c2 == "PINALSIGYAHRPI");
	std::string c3 = Convert("A", 1);
	assert(c3 == "A");
	std::string c4 = Convert("", 1);
	assert(c4 == "");

	int r1 = Reverse(123);
	assert(r1 == 321);
	int r2 = Reverse(-123);
	assert(r2 == -321);
	int r3 = Reverse(120);
	assert(r3 == 21);
	int r4 = Reverse(1000000003);
	assert(r4 == 0);
	int r5 = Reverse(-1000000003);
	assert(r5 == 0);

	int ma1 = MaxArea({ 1,8,6,2,5,4,8,3,7 });
	assert(ma1 == 49);

	std::string i2r1 = IntToRoman(3749);
	assert(i2r1 == "MMMDCCXLIX");
	std::string i2r2 = IntToRoman(58);
	assert(i2r2 == "LVIII");
	std::string i2r3 = IntToRoman(1994);
	assert(i2r3 == "MCMXCIV");

	int r2i1 = RomanToInt("III");
	assert(r2i1 == 3);
	int r2i2 = RomanToInt("LVIII");
	assert(r2i2 == 58);
	int r2i3 = RomanToInt("MCMXCIV");
	assert(r2i3 == 1994);

	std::string p1 = LongestCommonPrefix({ "flower", "flow", "flight" });
	assert(p1 == "fl");
	std::string p2 = LongestCommonPrefix({ "dog", "racecar", "car" });
	assert(p2 == "");

	std::vector<std::vector<int>> ts1 = ThreeSum({ -1, 0, 1, 2, -1, -4 });
	assert(ts1 == std::vector<std::vector<int>>({ { -1, -1, 2 }, {-1, 0, 1} }));
	std::vector<std::vector<int>> ts2 = ThreeSum({ 0, 1, 1 });
	assert(ts2.empty());
	std::vector<std::vector<int>> ts3 = ThreeSum({ 0, 0, 0 });
	assert(ts3 == std::vector<std::vector<int>>({ {0, 0, 0} }));

	int tsc1 = ThreeSumClosest({ -1, 2, 1, -4 }, 1);
	assert(tsc1 == 2);
	int tsc2 = ThreeSumClosest({ 0, 0, 0 }, 1);
	assert(tsc2 == 0);

	std::vector<std::string> lc1 = LetterCombinations("23");
	assert(lc1 == std::vector<std::string>({"ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"}));

	bool brac1 = IsValid("()");
	assert(brac1 == true);
	bool brac2 = IsValid("()[]{}");
	assert(brac2 == true);
	bool brac3 = IsValid("(]");
	assert(brac3 == false);
	bool brac4 = IsValid("([])");
	assert(brac4 == true);
	bool brac5 = IsValid("([)]");
	assert(brac5 == false);

	return 0;
}
