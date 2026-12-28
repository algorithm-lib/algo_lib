#include "../misc/huffman_coding.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string input = "aaaajsbfahlshafvhsladfvhslsahfdsdalkhfvsadlkhvsakhfvhsvfsgadgdsagsa";
        huffman huffman;
        auto mapping = huffman.calculate_mapping(input);
        auto encoded = huffman.encode(input, mapping);
        auto decoded = huffman.decode(encoded, mapping);
        assert(input == decoded);
    }
    // test 2
    {
        std::string input = "jsabgsvalhfvsjhfvhvasljhdvhasjvdfhasvfhvslhfavshfvdsh";
        huffman huffman;
        auto mapping = huffman.calculate_mapping(input);
        auto encoded = huffman.encode(input, mapping);
        auto decoded = huffman.decode(encoded, mapping);
        assert(input == decoded);
    }
    // test 3
    {
        std::string input =
            "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
        huffman huffman;
        auto mapping = huffman.calculate_mapping(input);
        auto encoded = huffman.encode(input, mapping);
        auto decoded = huffman.decode(encoded, mapping);
        // decoded string is equal "a" , should not work like this
        assert(input == decoded);
    }
    // test 4
    {
        std::string input = "hvasjhvhvlhsghsagvsadgvsadhgsnasgjkbskjgsjkgsb";
        huffman huffman;
        auto mapping = huffman.calculate_mapping(input);
        auto encoded = huffman.encode(input, mapping);
        auto decoded = huffman.decode(encoded, mapping);
        assert(input == decoded);
    }
    // test 5
    {
        std::string input = "lasdhgvaslhgvshgvaglhvgalvui2tgiylvli3ktygi32ytg2t3iytg";
        huffman huffman;
        auto mapping = huffman.calculate_mapping(input);
        auto encoded = huffman.encode(input, mapping);
        auto decoded = huffman.decode(encoded, mapping);
        assert(input == decoded);
    }

    return 0;
}
