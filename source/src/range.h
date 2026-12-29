#pragma once
#include <qstring.h>
#include <algorithm>
using QiIntRange = std::pair<int, int>;
using QiLongRange = std::pair<long long, long long>;
using QiFloatRange = std::pair<float, float>;
using QiDoubleRange = std::pair<double, double>;
namespace QiRange
{
	constexpr int Restricted(int value, const QiIntRange& range)
	{
		return std::clamp(value, range.first, range.second);
	}
	constexpr long long Restricted(long long value, const QiLongRange& range)
	{
		return std::clamp(value, range.first, range.second);
	}
	constexpr float Restricted(float value, const QiFloatRange& range)
	{
		return std::clamp(value, range.first, range.second);
	}
	constexpr double Restricted(double value, const QiDoubleRange& range)
	{
		return std::clamp(value, range.first, range.second);
	}
	constexpr int Restricted(int value, int max, int min = 0)
	{
		return std::clamp(value, max, min);
	}
	constexpr long long Restricted(long long value, long long max, long long min = 0ll)
	{
		return std::clamp(value, max, min);
	}
	constexpr float Restricted(float value, float max, float min = 0.0f)
	{
		return std::clamp(value, max, min);
	}
	constexpr double Restricted(double value, double max, double min = 0.0f)
	{
		return std::clamp(value, max, min);
	}
	constexpr int Correct(int value, const QiIntRange& range, int defaultValue = 0)
	{
		if (value < range.first || value > range.second) return defaultValue;
		return value;
	}
	constexpr long long Correct(long long value, const QiLongRange& range, long long defaultValue = 0ll)
	{
		if (value < range.first || value > range.second) return defaultValue;
		return value;
	}
	constexpr float Correct(float value, const QiFloatRange& range, float defaultValue = 0.0f)
	{
		if (value < range.first || value > range.second) return defaultValue;
		return value;
	}
	constexpr double Correct(double value, const QiDoubleRange& range, double defaultValue = 0.0)
	{
		if (value < range.first || value > range.second) return defaultValue;
		return value;
	}
	constexpr int Correct(int value, int max, int min = 0, int defaultValue = 0)
	{
		if (value < min || value > max) return defaultValue;
		return value;
	}
	constexpr long long Correct(long long value, long long max, long long min = 0ll, long long defaultValue = 0ll)
	{
		if (value < min || value > max) return defaultValue;
		return value;
	}
	constexpr float Correct(float value, float max, float min = 0.0f, float defaultValue = 0.0f)
	{
		if (value < min || value > max) return defaultValue;
		return value;
	}
	constexpr double Correct(double value, double max, double min = 0.0, double defaultValue = 0.0)
	{
		if (value < min || value > max) return defaultValue;
		return value;
	}
}