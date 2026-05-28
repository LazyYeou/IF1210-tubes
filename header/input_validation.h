#ifndef INPUT_VALIDATION_H
#define INPUT_VALIDATION_H

/**
 * @brief Validates if a string is a properly formatted URL.
 * @param url The URL string to validate.
 * @return SUCCESS if valid, FAILURE otherwise.
 */
int isValidUrl(const char *url);

/**
 * @brief Validates if a string contains only numeric characters.
 * @param numStr The string to validate.
 * @return SUCCESS if valid numeric string, FAILURE if not.
 */
int isValidNumber(const char *numStr);

#endif