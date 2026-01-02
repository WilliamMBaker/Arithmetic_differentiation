#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define MAX_PRIME 1000000 // Sieve primes up to 10^6 (enough for factoring up to 10^12)

typedef enum
{
	undefined = 0,
	mortal,
	immortal,
	zombie,
} num_type_t;

uint32_t primes[MAX_PRIME] = {0};
uint16_t primes_count = 0;

uint16_t generate_primes(void);
uint64_t arithmetic_derivative(uint64_t n);
uint64_t diff_behavior(uint64_t n, uint64_t max_steps, num_type_t *return_type);

// Sieve of Eratosthenes to precompute primes up to MAX_PRIME
uint16_t generate_primes(void)
{
	uint16_t p_count = 0;

	uint8_t is_prime[MAX_PRIME + 1] = {0};
	for (int i = 2; i <= MAX_PRIME; i++)
	{
		is_prime[i] = 1;
	}

	for (int i = 2; i * i <= MAX_PRIME; i++)
	{
		if (is_prime[i])
		{
			for (int j = i * i; j <= MAX_PRIME; j += i)
			{
				is_prime[j] = 0;
			}
		}
	}

	// Count primes
	for (int i = 2; i <= MAX_PRIME; i++)
	{
		if (is_prime[i])
		{
			p_count++;
		}
	}

	int idx = 0;
	for (int i = 2; i <= MAX_PRIME; i++)
	{
		if (is_prime[i])
		{
			primes[idx++] = i;
		}
	}

	return p_count;
}

// Efficient arithmetic derivative using prime factorization
uint64_t arithmetic_derivative(uint64_t n)
{
	uint64_t original_n = n;
	uint64_t result = 0;

	if (n <= 1)
	{
		printf("n <= 1\r\n");
		return 0;
	}

	for (int i = 0; i < primes_count && (uint64_t)primes[i] * primes[i] <= n; i++)
	{
		int p = primes[i];
		if (n % p == 0)
		{
			int count = 0;
			while (n % p == 0)
			{
				n /= p;
				count++;
			}
			// D(n) = n * sum(ai / pi)
			result += (uint64_t)count * original_n / p;
		}
	}

	// If n > 1, it's a remaining large prime factor
	if (n > 1)
	{
		result += original_n / n;
	}

	printf("%llu\r\n", result);
	return result;
}

// Floyd’s algorithm - assumes that if it's cyclic a fast propigating runner will catch a slow runner
uint64_t diff_behavior(uint64_t n, uint64_t max_steps, num_type_t *return_type)
{
	uint64_t order = 1; // Cyclic step count

	/* Floyd's variables */
	uint64_t tortoise = n;
	uint64_t hare = arithmetic_derivative(n);

	/* Behaviour detection */
	uint64_t steps = 0;
	uint64_t prev = n;

	while (hare != 0 && arithmetic_derivative(hare) != 0 && steps < max_steps)
	{
		// Cycle detected
		if (tortoise == hare)
		{
			break;
		}

		tortoise = arithmetic_derivative(tortoise);
		hare = arithmetic_derivative(arithmetic_derivative(hare));

		steps++;

		// Divergence check: strictly increasing and large
		if (hare > prev && hare > (1ULL << 40)) // e.g. > ~1 trillion
		{
			*return_type = immortal;
			return 0;
		}

		prev = hare;
	}

	// Exceeded iteration limit, unknown outcome
	if (steps >= max_steps)
	{
		*return_type = undefined;
		return 0;
	}

	// No cycle
	if (hare == 0 || arithmetic_derivative(hare) == 0)
	{
		*return_type = mortal;
		return 0;
	}

	// Get cycle length
	hare = arithmetic_derivative(tortoise);
	while (hare != tortoise)
	{
		hare = arithmetic_derivative(hare);
		order++;
	}

	*return_type = zombie;
	return order;
}

int main()
{
	primes_count = generate_primes();

#if 0 /* Single diff */
	while (1)
	{
		uint64_t n;
		printf("Enter a positive integer (up to ~10^12): ");
		if (scanf("%llu", &n) != 1)
		{
			printf("Invalid input.\n");
			return 1;
		}

		uint64_t deriv = arithmetic_derivative(n);
		printf("D(%llu) = %llu\n", n, deriv);
	}

#elif 0 /* Loop behavior detection*/
	static const uint64_t up_to = 10000000;

	clock_t begin = clock();

	for (uint64_t i = 0; i < up_to; i++)
	{
		num_type_t type = undefined;
		uint64_t cycles = diff_behavior(i, 100, &type);

		switch (type)
		{
		case undefined:
			printf("n %llu\tis undefined\r\n", i);
			break;
		case mortal:
			printf("n %llu\tis mortal\r\n", i);
			break;
		case immortal:
			printf("n %llu\tis immortal\r\n", i);
			break;
		case zombie:
			printf("n %llu\tis a zombie (%llu cycles)\r\n", i, cycles);
			break;
		default:
			break;
		}

		// uint64_t deriv = arithmetic_derivative(i);
		// printf("%llu -> %llu\r\n", i, deriv);

		// if (i % (up_to / 100) == 0)
		// 	printf("%d%%\r\n", (i * 100) / up_to);
	}

	clock_t end = clock();
	double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
	printf("Done ( %f )\r\n", time_spent);

#else /* Single behavior detection */
	for (int i = 0; i < 10; i++)
	{
		arithmetic_derivative(i);
		// printf("%llu\r\n", arithmetic_derivative(i));
	}

	// uint64_t number = 7 * 7 * 7 * 7 * 7 * 7 * 7;

	// num_type_t type = undefined;
	// uint64_t cycles = diff_behavior(number, 100, &type);

	// switch (type)
	// {
	// case undefined:
	// 	printf("n %llu\tis undefined\r\n", number);
	// 	break;
	// case mortal:
	// 	printf("n %llu\tis mortal\r\n", number);
	// 	break;
	// case immortal:
	// 	printf("n %llu\tis immortal\r\n", number);
	// 	break;
	// case zombie:
	// 	printf("n %llu\tis a zombie (%llu cycles)\r\n", number, cycles);
	// 	break;
	// default:
	// 	break;
	// }
#endif

	return 0;
}
