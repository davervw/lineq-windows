#include <stdio.h>

#include "frac.h"
#include "gcf.h"

int main(void)
{
	const short gcf_a = 48;
	const short gcf_b = 18;
	const char* fraction_a_text = "1/6";
	const char* fraction_b_text = "1/4";

	struct frac fraction_a;
	struct frac fraction_b;
	if (!frac_from_string(fraction_a_text, &fraction_a) || !frac_from_string(fraction_b_text, &fraction_b))
		return 1;

	short gcf_result = gcf(gcf_a, gcf_b);
	struct frac fraction_sum = frac_add(fraction_a, fraction_b);
	const char* fraction_a_display = frac_to_string(fraction_a);
	const char* fraction_b_display = frac_to_string(fraction_b);
	const char* fraction_sum_display = frac_to_string(fraction_sum);

	printf("GCF(%d, %d) = %d\n", gcf_a, gcf_b, gcf_result);
	printf("%s + %s = %s\n", fraction_a_display, fraction_b_display, fraction_sum_display);
	return 0;
}
