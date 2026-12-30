add_fuzz_target(fuzz_decimal_cents ${CMAKE_CURRENT_LIST_DIR}/fuzz_decimal_cents.cpp
                ${FUZZ_REPO_ROOT}/src/modules/billing/paypal/PayPalParse.cpp)
