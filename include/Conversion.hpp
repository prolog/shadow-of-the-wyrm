#pragma once
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <time.h>
#include "common.hpp"
#include "Colours.hpp"
#include "EquipmentTypes.hpp"

// Forward declarations
namespace boost
{
  namespace uuids
  {
    struct uuid;
  }
}

class Convert
{
  public:
    template <class T> static T from_string(const std::string& str)
    {
      T converted_string;
      std::istringstream buffer(str);
      buffer >> converted_string;
      return converted_string;
    }

    template <typename T> static std::time_t to_time_t(T tp)
    {
      using namespace std::chrono;

      auto new_time_t = time_point_cast<system_clock::duration>(tp - T::clock::now() + system_clock::now());
      return system_clock::to_time_t(new_time_t);
    }

  protected:
    Convert();
    ~Convert() = default;
};

class String
{
  public:
    static std::string clean(const std::string& str);
    static std::vector<std::string> clean_and_trim(const std::vector<std::string>& strs);
    static std::vector<std::string> split(const std::string& split_str, const std::string& split_on);
    static std::set<std::string> create_string_set_from_csv_string(const std::string& csv_str, const bool include_empty_str = false);
    static std::vector<std::string> create_string_vector_from_csv_string(const std::string& csv_str);
    static std::vector<std::string> create_string_vector_from_psv_string(const std::string& psv_str);
    static std::map<std::string,std::string> create_properties_from_string(const std::string& properties_str);
    static std::map<std::string,std::string> create_properties_from_string_vector(const std::vector<std::string>& properties_v);
    static std::vector<Colour> create_colour_vector_from_csv_string(const std::string& csv_str);
    static std::vector<int> create_int_vector_from_csv_string(const std::string& csv_str);
    static std::string create_csv_from_string_vector(const std::vector<std::string>& str_vec, const int num_spaces = 0);
    static std::string create_csv_from_string_map(const std::map<std::string, std::string>& str_map);
    static std::string create_string_from_coordinate(const Coordinate& c);
    static Coordinate create_coordinate_from_string(const std::string& coord_s);
    static void reset_and_pad(std::string& string_to_reset_and_pad, const uint num_cols);
    static std::string centre(const std::string& string_to_centre, const uint num_cols);
    static std::string right(const std::string& string_to_right_justify, const uint num_cols);
    static std::vector<std::string> tokenize(const std::string& string_to_tokenize, const std::string& delimiters, const bool include_tokens = false);
    static std::pair<int, int> create_width_height(const std::string& width_height_string);

    static bool to_bool(const std::string& str);
    static int to_int(const std::string& str);
    static uint to_uint(const std::string& str);
    static float to_float(const std::string& str);
    static double to_double(const std::string& str);
    static Colour to_colour(const std::string& str, const Colour default_colour);
    static bool is_whitespace(const std::string& str);
    static std::string add_trailing_spaces(const std::string& str, const uint max_size);
    static std::string to_lower(const std::string& str);

  protected:
    String();
    ~String();
};

class File
{
  public:
    // Converts the contents of a text file to a string, newlines and all.
    static std::string to_string(const std::string& filename, const std::map<std::string, std::string>& char_replacements = {});

    // Converts the contents of a text file to a string, removing any newlines.
    static std::string to_resource_string(const std::string& filename, const std::map<std::string, std::string>& char_replacements = {});

    static std::string harmonize_dirname(const std::string& dirname);

  protected:
    File();
    ~File();

    static std::string update_text_format_specifiers(const std::string& unprocessed_res_str);
};

class Integer
{
  public:
    template <class T> inline static std::string to_string_key_at_given_position_in_rc_map(const std::map<std::string, T>& map, const int pos)
    {
      int cur = -1;
      std::string key;

      if (!map.empty())
      {
        auto map_it = map.begin();

        while (map_it != map.end() && cur <= pos)
        {
          auto& second_val = map_it->second;

          if (second_val->get_user_playable())
          {
            cur++;
          }

          if (cur == pos)
          {
            key = map_it->first;
            break;
          }

          map_it++;
        }

      }

      return key;
    }

    template <class T> inline static std::string to_string_key_at_given_position_in_map(const std::map<std::string, T>& map, const int pos)
    {
      int cur = -1;
      std::string key;

      if (!map.empty())
      {
        typename std::map<std::string, T>::const_iterator map_it = map.begin();

        while (map_it != map.end() && cur <= pos)
        {
          auto second_val = map_it->second;
          cur++;

          if (cur == pos)
          {
            key = map_it->first;
            break;
          }

          map_it++;
        }

      }

      return key;
    }

  protected:
    Integer();
    ~Integer();
};

class Uuid
{
  public:
    static std::string to_string(const boost::uuids::uuid& uuid);

  protected:
    Uuid();
    ~Uuid();
};

class Float
{
  public:
    static std::string to_string(const float f, const int precision = 6);

  protected:
    Float();
};

class Char
{
  public:
    static int keyboard_selection_char_to_int(const char character, const char char_subtr_val = 'a');
    static int keyboard_selection_int_to_int(const int val, const char offset);
  protected:
    Char();
    ~Char();
};
