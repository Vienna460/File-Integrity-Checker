#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

#define BUFFER_SIZE 4096

int compute_sha256(const char *filename, char outputBuffer[65]) {
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int hash_len;
    unsigned char buffer[BUFFER_SIZE];

    EVP_MD_CTX *mdctx = NULL;
    FILE *file = NULL;

    mdctx = EVP_MD_CTX_new();
    if (!mdctx) {
        printf("Error creating context\n");
        return 0;
    }

    if (EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1) {
        printf("Error initializing digest\n");
        goto cleanup;
    }

    file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        goto cleanup;
    }

    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) != 0) {
        EVP_DigestUpdate(mdctx, buffer, bytesRead);
    }

    EVP_DigestFinal_ex(mdctx, hash, &hash_len);

    // Convert to hex
    for (unsigned int i = 0; i < hash_len; i++) {
        sprintf(outputBuffer + (i * 2), "%02x", hash[i]);
    }

    outputBuffer[64] = '\0';

cleanup:
    if (file) fclose(file);
    if (mdctx) EVP_MD_CTX_free(mdctx);

    return (file != NULL);
}

// Save Hash
int save_hash(const char *filename, const char *outfile){
	char hash[65];
	
	if (!compute_sha256(filename, hash)){
		return 0;
		}
		
	FILE *out = fopen(outfile, "w");
	if (!out){
		perror("Error writing hash file");
		return 0;
		}
	
	fprintf(out, "%s\n",hash);
	fclose(out);
	
	printf("Hash saved to %s\n", outfile);
	return 1;
	}
	
// Verify Hash
int verify_hash(const char *filename, const char * hashFile){
	char current_hash[65];
	char stored_hash[65];
	
	if (!compute_sha256(filename, current_hash)){
		return 0;
		}
		
	FILE *file = fopen(hashFile, "r");
	if (!file){
		perror("Error opening hash file");
		return 0;
		}
	
	if (!fgets(stored_hash, sizeof(stored_hash),file)){
		printf("Error reading hash file\n");
		fclose(file);
		return 0;
		}
		
		fclose(file);
		
	//remove newline if exists
	stored_hash[strcspn(stored_hash, "\n")] = 0;
	if (strcmp(current_hash, stored_hash) == 0){
		printf("File is intact\n");
		}	else{
			printf("File has been modified\n");
			printf("Expected: %s\n", stored_hash);
			printf("Actual: %s\n",current_hash);
			}
			return 1;
	}
	
// Print Hasjh
void show_usage(const char *prog){
	printf("Usage:\n");
	printf("	%s hash <file>\n", prog);
	printf("	%s save <file> <output>\n", prog);
	printf("	%s verify <file> <hashfile>\n", prog);
	}

void print_hash(const char *filename) {
    char hash[65];

    if (compute_sha256(filename, hash)) {
        printf("SHA-256 (%s): %s\n", filename, hash);
    }
}

// Main
int main(int argc, char *argv[]){
	if (argc < 3){
		show_usage(argv[0]);
		return 1;
	}
	
	if (strcmp(argv[1], "hash") == 0){
		print_hash(argv[2]);
	}
	else if (strcmp(argv[1], "save") == 0){
		if (argc < 4){
			show_usage(argv[0]);
			return 1;
		}
		save_hash(argv[2], argv[3]);
	}
	else if (strcmp(argv[1], "verify") == 0){
		if(argc < 4){
			show_usage(argv[0]);
			return 1;
		}
		verify_hash(argv[2], argv[3]);
	}
	else{
		show_usage(argv[0]);
	}
	
	return 0;
}
