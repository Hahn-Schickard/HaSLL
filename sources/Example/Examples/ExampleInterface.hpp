#ifndef __HASLL_LOGGER_EXAMPLES_INTERFACE_HPP
#define __HASLL_LOGGER_EXAMPLES_INTERFACE_HPP

#include <memory>

/**
 * This is an example interface class used privetly to implement various
 * examples and call them from within the main method. It is used to seperate
 * each example use case for ease of understanding.
 *
 * THIS IS NOT PART OF THE LIBRARY!
 */
struct ExampleInterface {

  virtual ~ExampleInterface() = default;

  virtual void run() = 0;
};

using ExampleInterfacePtr = std::shared_ptr<ExampleInterface>;

#endif //__HASLL_LOGGER_EXAMPLES_INTERFACE_HPP