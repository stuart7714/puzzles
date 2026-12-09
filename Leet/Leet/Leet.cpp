#include <algorithm>
#include <array>
#include <cassert>
#include <format>
#include <iostream>
#include <optional>
#include <queue>
#include <set>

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

	return 0;
}
