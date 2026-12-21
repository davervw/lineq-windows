#ifdef FRAC_TESTS
#include <assert.h>

#include "frac.h"

int main(void)
{
	struct frac a = {1, 6};
	struct frac b = {1, 4};
	frac_common_denominator(&a, &b);
	assert(a.n == 2 && a.d == 12);
	assert(b.n == 3 && b.d == 12);

	struct frac result = frac_add((struct frac){1, 6}, (struct frac){1, 4});
	assert(result.n == 5 && result.d == 12);

	result = frac_subtract((struct frac){1, 6}, (struct frac){1, 4});
	assert(result.n == -1 && result.d == 12);

	result = frac_multiply((struct frac){2, 3}, (struct frac){3, 4});
	assert(result.n == 1 && result.d == 2);

	result = frac_multiply((struct frac){30000, 30001}, (struct frac){30001, 30000});
	assert(result.n == 1 && result.d == 1);

	result = frac_divide((struct frac){2, 3}, (struct frac){4, 5});
	assert(result.n == 5 && result.d == 6);

	assert(frac_compare((struct frac){1, 3}, (struct frac){1, 4}) == 1);
	assert(frac_compare((struct frac){1, 4}, (struct frac){1, 3}) == -1);
	assert(frac_compare((struct frac){2, 6}, (struct frac){1, 3}) == 0);
	assert(frac_compare((struct frac){3, 2}, (struct frac){4, 3}) == 1);
	assert(frac_compare((struct frac){4, 3}, (struct frac){3, 2}) == -1);

	return 0;
}
#endif
