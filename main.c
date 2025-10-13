#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define MAX_PRIME 1000000 // Sieve primes up to 10^6 (enough for factoring up to 10^12)

uint32_t primes[MAX_PRIME] = {0};
int primes_count = 0;

// Sieve of Eratosthenes to precompute primes up to MAX_PRIME
void generate_primes()
{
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
			primes_count++;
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
}

// Efficient arithmetic derivative using prime factorization
uint64_t arithmetic_derivative(uint64_t n)
{
	uint64_t original_n = n;
	uint64_t result = 0;

	if (n <= 1)
	{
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

	return result;
}

int main()
{
	generate_primes();

#if 0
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
#else
	static const uint64_t up_to = 1000000;

	printf("Start...");
	clock_t begin = clock();

	for (uint64_t i = 0; i < up_to; i++)
	{
		uint64_t deriv = arithmetic_derivative(i);

		// if (i % (up_to / 100) == 0)
		// 	printf("%d%%\r\n", (i * 100) / up_to);
	}

	clock_t end = clock();
	double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
	printf("Done ( %f )\r\n", time_spent);

#endif

	return 0;
}
