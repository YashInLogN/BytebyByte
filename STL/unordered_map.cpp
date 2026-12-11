#include<iostream>
#include<unordered_map>
#include<string>
#include<cstddef>


int main()
{
    std::vector<std::string> labels{"car", "person", "car", "bicycle", "person", "car"};
    std::unordered_map<std::string, std::size_t> keys;
    for(const std::string& label: labels)
    {
        ++keys[label];
    }

    for(const auto& [label, key] : keys)
    {
        std::cout << label << " appeared " << key << " times" << '\n';
    }
    return 0;
}