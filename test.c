#include <stddef.h>
#include <stdio.h>
#include <sys/time.h>
#include <pthread.h>

void	*calc_int(void *data);
void	*calc_float(void *data);

typedef struct s_int_args
{
	int	num;
	int	factor;
	unsigned long long repetitons;
	long start;
}	t_int_args;

typedef struct s_float_args
{
	float	num;
	unsigned long long repetitons;
	long start;
}	t_float_args;

int	main( void )
{
	struct timeval	tv;
	long			start;
	pthread_t		threads[2];
	t_int_args		int_args;
	t_float_args	float_args;
	int				num = 1000;
	unsigned long long repetitons = 10000000;

	int_args.factor = 1000;
	int_args.num = num;
	float_args.num = (float)num;
	int_args.repetitons = repetitons;
	float_args.repetitons = repetitons;
	gettimeofday(&tv, NULL);
	start = tv.tv_sec * 1000 + tv.tv_usec / 1000;
	int_args.start = start;
	float_args.start = start;
	pthread_create(&(threads[0]), NULL, calc_int, &int_args);
	pthread_create(&(threads[1]), NULL, calc_float, &float_args);
	pthread_join((threads[0]), NULL);
	pthread_join((threads[1]), NULL);
	return 0;
}

void	*calc_int(void *data)
{
	struct timeval	tv;
	long			passed;
	t_int_args *args = (t_int_args *)data;

	int	calc = args->num * args->factor;
	for (unsigned long long i = 0; i < args->repetitons; i++) {
		calc /= 2;
		calc *= 2;
	}

	gettimeofday(&tv, NULL);
	passed = (tv.tv_sec * 1000 + tv.tv_usec / 1000) - args->start;
	printf("Integer calculation took: %ldms\nresult = %d\n----------\n", \
			passed, calc / args->factor);
	return NULL;
}

void	*calc_float(void *data)
{
	struct timeval	tv;
	long			passed;
	t_float_args *args = (t_float_args *)data;
	float calc = args->num;

	for (unsigned long long i = 0; i < args->repetitons; i++) {
		calc /= 2;
		calc *= 2;
	}

	gettimeofday(&tv, NULL);
	passed = (tv.tv_sec * 1000 + tv.tv_usec / 1000) - args->start;
	printf("Float calculation took: %ldms\nresult = %f\n----------\n", \
			passed, calc);
	return NULL;
}
