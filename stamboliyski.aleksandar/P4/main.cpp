#include <iostream>
#include <stdexcept>
#include <cstdlib>

namespace stamboliyski
{
  size_t getLen(const char *str)
  {
    if (!str)
    {
      return 0;
    }
    size_t lenght = 0;
    while (str[lenght] != '\0')
    {
      lenght++;
    }
    return lenght;
  }

  bool inputStr(char **arr) noexcept
  {
    const size_t set_arr_size = 51;
    char temp_arr[set_arr_size];
    if (!(std::cin >> temp_arr))
    {
      return false;
    }
    size_t sizecount = 0;
    for (size_t i = 0; i < set_arr_size; i++)
    {
      if (temp_arr[i] == '\0')
      {
        break;
      }
      else
      {
        sizecount++;
      }
    }
    *arr = static_cast< char * >(malloc(sizecount + 1));
    if (*arr == nullptr)
    {
      return false;
    }
    for (size_t i = 0; i < sizecount; i++)
    {
      (*arr)[i] = temp_arr[i];
    }
    (*arr)[sizecount] = '\0';
    return true;
  }

  void popin(char *arr, size_t *index, char character)
  {
    arr[*index] = character;
    (*index)++;
  }

  void taskUniTwo(const char *arr_one, const char *arr_two, char **bigar) noexcept
  {
    const size_t size_one = getLen(arr_one);
    const size_t size_two = getLen(arr_two);
    size_t higher = size_one;
    if (size_two > higher)
    {
      higher = size_two;
    }
    size_t index = 0;
    for (size_t i = 0; i < higher; i++)
    {
      if (size_one > i)
      {
        popin(*bigar, &index, arr_one[i]);
      }
      if (size_two > i)
      {
        popin(*bigar, &index, arr_two[i]);
      }
    }
    (*bigar)[size_one + size_two] = '\0';
    std::cout << *bigar << "\n";
  }

  size_t countNumbersInStr(const char *arr)
  {
    const char *const nums = {"0123456789"};
    const size_t size_nums_array = 10;
    size_t count = 0;
    for (size_t i = 0; i < getLen(arr); i++)
    {
      for (size_t j = 0; j < size_nums_array; j++)
      {
        if (arr[i] == nums[j])
        {
          count++;
        }
      }
    }
    return count;
  }

  void taskDgtSnd(const char *arr_one, const char *arr_two, char **numarr) noexcept
  {
    const size_t size_two = getLen(arr_two);
    const char *const nums = {"0123456789"};
    const size_t size_nums_array = 10;
    const size_t count = countNumbersInStr(arr_two);
    if (count > 0)
    {
      size_t index = 0;
      for (size_t i = 0; i < size_two; i++)
      {
        for (size_t j = 0; j < size_nums_array; j++)
        {
          if (arr_two[i] == nums[j])
          {
            popin(*numarr, &index, arr_two[i]);
          }
        }
      }
      (*numarr)[count] = '\0';
      std::cout << arr_one << *numarr << "\n";
    }
    else
    {
      std::cout << arr_one << "\n";
    }
  }
  void freeAll(char *str_one, char *str_two, char *bigarr, char *numarr)
  {
    free(str_one);
    free(str_two);
    free(bigarr);
    free(numarr);
  }
}

int main()
{
  const int bad_aloc_err = 1;
  char *str_one = nullptr;
  char *str_two = nullptr;
  char *bigarr = nullptr;
  char *numarr = nullptr;
  if ((!stamboliyski::inputStr(&str_one)) || (!stamboliyski::inputStr(&str_two)))
  {
    std::cerr << "Input error or bad alloc\n";
    stamboliyski::freeAll(str_one, str_two, bigarr, numarr);
    return bad_aloc_err;
  }
  std::cout << str_one << "\n";
  std::cout << str_two << "\n";
  bool bad_alloc_check = false;
  bigarr = static_cast< char * >(malloc(stamboliyski::getLen(str_one) + stamboliyski::getLen(str_two) + 1));
  numarr = static_cast< char * >(malloc(stamboliyski::countNumbersInStr(str_two) + 1));
  if (bigarr == nullptr || numarr == nullptr)
  {
    std::cerr << "Bad alloc at dgt snd \n";
    bad_alloc_check = true;
  }
  if (bad_alloc_check != true)
  {
    stamboliyski::taskUniTwo(str_one, str_two, &bigarr);
    stamboliyski::taskDgtSnd(str_one, str_two, &numarr);
  }

  if (bad_alloc_check == true)
  {
    stamboliyski::freeAll(str_one, str_two, bigarr, numarr);
    return bad_aloc_err;
  }
  stamboliyski::freeAll(str_one, str_two, bigarr, numarr);
  return 0;
}
