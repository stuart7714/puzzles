#include <algorithm>
#include <format>
#include <iostream>
#include <optional>
#include <queue>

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

	return 0;
}
