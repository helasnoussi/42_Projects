#include <stdio.h>
#include <string.h>

char	*ft_strcpy(char *s1, char *s2);

int	main(void)
{
	char	src1[] = "Hello World";
	char	dest1[20];
	char	src2[] = "42";
	char	dest2[10];
	char	src3[] = "";
	char	dest3[5];
	char	src4[] = "Test with spaces";
	char	dest4[30];

	printf("=== Test de ft_strcpy ===\n\n");
	// Test 1: Chaîne normale
	ft_strcpy(dest1, src1);
	printf("Test 1:\n");
	printf("Source: \"%s\"\n", src1);
	printf("Destination: \"%s\"\n", dest1);
	printf("Résultat: %s\n\n", strcmp(dest1, src1) == 0 ? "✓ PASS" : "✗ FAIL");
	// Test 2: Chaîne courte
	ft_strcpy(dest2, src2);
	printf("Test 2:\n");
	printf("Source: \"%s\"\n", src2);
	printf("Destination: \"%s\"\n", dest2);
	printf("Résultat: %s\n\n", strcmp(dest2, src2) == 0 ? "✓ PASS" : "✗ FAIL");
	// Test 3: Chaîne vide
	ft_strcpy(dest3, src3);
	printf("Test 3:\n");
	printf("Source: \"%s\"\n", src3);
	printf("Destination: \"%s\"\n", dest3);
	printf("Résultat: %s\n\n", strcmp(dest3, src3) == 0 ? "✓ PASS" : "✗ FAIL");
	// Test 4: Chaîne avec espaces
	ft_strcpy(dest4, src4);
	printf("Test 4:\n");
	printf("Source: \"%s\"\n", src4);
	printf("Destination: \"%s\"\n", dest4);
	printf("Résultat: %s\n\n", strcmp(dest4, src4) == 0 ? "✓ PASS" : "✗ FAIL");
	return (0);
}
