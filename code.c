#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define SIGNATURE "<VALID>"

typedef struct
{
    char user_name[20];
    char password[20];
} user;

void register_user()
{
    FILE *file = fopen("user.dat", "ab");
    if (file == NULL)
    {
        printf("Error Occured !! Failed to open the file\n");
        return;
    }
    user newuser;
    printf("Enter the name of the user: ");
    fgets(newuser.user_name, sizeof(newuser.user_name), stdin);
    newuser.user_name[strcspn(newuser.user_name, "\n")] = 0; // Remove trailing newline

    printf("Enter the password: ");
    fgets(newuser.password, sizeof(newuser.password), stdin);
    newuser.password[strcspn(newuser.password, "\n")] = 0; // Remove trailing newline

    fwrite(&newuser, sizeof(user), 1, file);
    printf("User Registeration successful\n");
    fclose(file);
}

int login_user()
{
    FILE *file = fopen("user.dat", "rb");
    if (file == NULL)
    {
        printf("Error occured !! Failed to open file\n");
        return 0;
    }
    user checkuser;
    char usern[20];
    char userp[20];
    int login_success = 0;
    
    printf("Enter the username: ");
    fgets(usern, sizeof(usern), stdin);
    usern[strcspn(usern, "\n")] = 0; // Remove trailing newline

    printf("Enter the password: ");
    fgets(userp, sizeof(userp), stdin);
    userp[strcspn(userp, "\n")] = 0; // Remove trailing newline

    while (fread(&checkuser, sizeof(user), 1, file))
    {
        if (strcmp(checkuser.user_name, usern) == 0 && strcmp(checkuser.password, userp) == 0)
        {
            login_success = 1;
            break;
        }
    }
    fclose(file);

    if (login_success == 1)
    {
        printf("You are successfully logged in.... \n");
        return 1;
    }
    else
    {
        printf("Wrong details !! PLease verify your data and try again\n");
        return 0;
    }
}

void secure_vipe(char *inputfile)
{
    FILE *fo = fopen(inputfile, "rb");
    if (fo == NULL)
        return;

    fseek(fo, 0, SEEK_END);
    int len = ftell(fo);
    rewind(fo);

    fclose(fo);

    char *zero = (char *)calloc(len, sizeof(char));

    FILE *fi = fopen(inputfile, "r+b");
    fwrite(zero, 1, len, fi);
    free(zero);
    fclose(fi);

    if (remove(inputfile) == 0)
    {
        printf("The original file is shredded with zero and deleted !!\n");
    }
    else
    {
        printf("Failed to delete the file \n");
    }
}

void file_encrypt_save(char *inputfile, char *outputfile, char *password)
{
    FILE *fp = fopen(inputfile, "rb");
    if (fp == NULL) 
    {
        printf("Error: Input file does not exist!\n");
        return;
    }
    fseek(fp, 0, SEEK_END);
    long l = ftell(fp);
    rewind(fp);
    long siglen = strlen(SIGNATURE);
    int total_len = l + siglen;
    char *buffer = (char *)malloc(total_len);
    fread(buffer, 1, l, fp);
    memcpy(buffer + l, SIGNATURE, siglen);

    // reversing the char array
    int temp;
    for (int i = 0; i < total_len / 2; i++)
    {
        temp = buffer[i];
        buffer[i] = buffer[total_len - i - 1];
        buffer[total_len - i - 1] = temp;
    }

    for (int i = 0; i < total_len; i++)
    {
        buffer[i] = buffer[i] ^ password[i % strlen(password)];
    }
    fclose(fp);
    FILE *fo = fopen(outputfile, "wb");
    fwrite(buffer, 1, total_len, fo);
    fclose(fo);
    free(buffer);
}

void file_encrypt_securevipe(char *inputfile, char *outputfile, char *password)
{
    FILE *fp = fopen(inputfile, "rb");
    if (fp == NULL) 
    {
        printf("Error: Input file does not exist!\n");
        return;
    }
    fseek(fp, 0, SEEK_END);
    long l = ftell(fp);
    rewind(fp);
    long siglen = strlen(SIGNATURE);
    int total_len = l + siglen;
    char *buffer = (char *)malloc(total_len);
    fread(buffer, 1, l, fp);
    memcpy(buffer + l, SIGNATURE, siglen);
    // reversing the char array
    int temp;
    for (int i = 0; i < total_len / 2; i++)
    {
        temp = buffer[i];
        buffer[i] = buffer[total_len - i - 1];
        buffer[total_len - i - 1] = temp;
    }

    for (int i = 0; i < total_len; i++)
    {
        buffer[i] = buffer[i] ^ password[i % strlen(password)];
    }
    fclose(fp);
    FILE *fo = fopen(outputfile, "wb");
    fwrite(buffer, 1, total_len, fo);
    fclose(fo);
    free(buffer);
    secure_vipe(inputfile);
}

void file_decrypt(char *inputfile, char *outputfile, char *password)
{
    FILE *fp = fopen(inputfile, "rb");
    if (fp == NULL) 
    {
        printf("Error: Input file does not exist!\n");
        return;
    }
    fseek(fp, 0, SEEK_END);
    long l = ftell(fp);
    rewind(fp);
    char *reversebuffer = (char *)malloc(l);
    fread(reversebuffer, 1, l, fp);
    for (int i = 0; i < l; i++)
    {
        reversebuffer[i] = reversebuffer[i] ^ password[i % strlen(password)];
    }
    int temp;
    for (int i = 0; i < l / 2; i++)
    {
        temp = reversebuffer[i];
        reversebuffer[i] = reversebuffer[l - i - 1];
        reversebuffer[l-i-1] = temp;
    }
    fclose(fp);
    long size = strlen(SIGNATURE);
    char *int_check = reversebuffer + l - size;
    if (strncmp(int_check, SIGNATURE, size) == 0)
    {
        printf("Successfully decrpyted file\n");
        l = l - size;
        FILE *fo = fopen(outputfile, "wb");

        fwrite(reversebuffer, 1, l, fo);
        fclose(fo);
        free(reversebuffer);
        printf("File Decrypted successfully ...\n");
    }
    else
    {
        printf("Wrong Key!!\n");
        free(reversebuffer);
    }
}

int main()
{
    int choice;
    int loggedin = 0;
    while (1)
    {
        if (!loggedin)
        {
            printf("===================================================================\n");
            printf("                        FILE ENCRYPTION SYSTEM                     \n");
            printf("===================================================================\n");
            printf("1--> To register\n2--> To login\n3--> To Exit\nEnter Your Choice: ");
            scanf("%d", &choice);
            getchar(); // Clear the newline character left by scanf

            switch (choice)
            {
            case 1:
                printf("===================================================================\n");
                printf("                        SIGN UP                                \n");
                printf("===================================================================\n");
                register_user();
                break;
            case 2:
                printf("===================================================================\n");
                printf("                          LOGIN                                    \n");
                printf("===================================================================\n");
                loggedin = login_user();
                break;
            case 3:
                printf("......................... Thank you  ...........................");
                exit(0);

            default:
                printf("Enter valid choice !!\n");
                break;
            }
        }
        else
        {
            printf("===================================================================\n");
            printf("                         SECURE VAULT                              \n");
            printf("===================================================================\n");
            int choice2;
            printf("1-->To Encrypt and Save\n2-->To Encrypt and Secure vipe\n3-->To Decrypt\n4-->To Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &choice2);
            getchar(); // Clear the newline character left by scanf

            if(choice2==4){
                loggedin=0;
                printf("Logged out successfully.....\n");
                continue;
            }

            char inputfile[20];
            char outputfile[20];
            char password[20];
            char confirm_password[20];
            
            switch (choice2)
            {
            case 1:
                printf("Enter the name of input file :");
                fgets(inputfile, sizeof(inputfile), stdin);
                inputfile[strcspn(inputfile, "\n")] = 0;

                printf("Enter the name of outputfile :");
                fgets(outputfile, sizeof(outputfile), stdin);
                outputfile[strcspn(outputfile, "\n")] = 0;

                printf("Enter the password :");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = 0;
                
                if(strlen(password) == 0){
                    printf("Error: Password cannot be empty!\n");
                    break;
                }

                printf("Enter the password again:");
                fgets(confirm_password, sizeof(confirm_password), stdin);
                confirm_password[strcspn(confirm_password, "\n")] = 0;
                if(strcmp(password,confirm_password)==0){
                    printf("File Encryption in progress.....\n");
                    file_encrypt_save(inputfile,outputfile,password);
                    printf("File encrypted successfully!!!\n");
                    break;
                }
                else{
                    printf("Passwords do not match.... please check it again\n");
                    break;
                }
            case 2:
                printf("Enter the name of input file :");
                fgets(inputfile, sizeof(inputfile), stdin);
                inputfile[strcspn(inputfile, "\n")] = 0;

                printf("Enter the name of outputfile :");
                fgets(outputfile, sizeof(outputfile), stdin);
                outputfile[strcspn(outputfile, "\n")] = 0;

                printf("Enter the password :");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = 0;
                
                if(strlen(password) == 0){
                    printf("Error: Password cannot be empty!\n");
                    break;
                }
                
                printf("Enter the password again:");
                fgets(confirm_password, sizeof(confirm_password), stdin);
                confirm_password[strcspn(confirm_password, "\n")] = 0;
                if(strcmp(password,confirm_password)==0){
                    printf("File Encryption with file shredding in progress.....\n");
                    file_encrypt_securevipe(inputfile,outputfile,password);
                    printf("File Encryption with shredding Successful\n");
                break;
                }
                else{
                    printf("Passwords do not match...please check it again\n");
                    break;
                }
            case 3:
                printf("Enter the name of input file :");
                fgets(inputfile, sizeof(inputfile), stdin);
                inputfile[strcspn(inputfile, "\n")] = 0;

                printf("Enter the name of outputfile :");
                fgets(outputfile, sizeof(outputfile), stdin);
                outputfile[strcspn(outputfile, "\n")] = 0;

                printf("Enter the password :");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = 0;
                
                if(strlen(password) == 0){
                    printf("Error: Password cannot be empty!\n");
                    break;
                }

                printf("File decryption in progress.....\n");
                file_decrypt(inputfile,outputfile,password);
                break;

            default:
                printf("INVALID CHOICE !!! Please enter a valid choice....\n");
                break;
            }  
        }
    }
    return 0;
}