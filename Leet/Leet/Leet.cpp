#include <algorithm>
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

	return 0;
}
