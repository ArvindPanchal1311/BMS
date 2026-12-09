/*
 * cli.c
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */


#include <string.h>
#include <ctype.h>
#include <drv_uart_dma.h>
#include <stdbool.h>
#include <svc_cli.h>

/* CLI configuration */
#define CLI_RX_CHUNK_SIZE       64U
#define CLI_COMMAND_SIZE        64U

static SVC_CLI_CommandHandler_t appCommandHandler = NULL;

/* Internal command buffer */
static char cli_command_buffer[CLI_COMMAND_SIZE];

static uint16_t cli_command_length = 0U;
static bool cli_command_overflow = false;


void SVC_CLI_SetCommandHandler(SVC_CLI_CommandHandler_t handler)
{
    appCommandHandler = handler;
}

/* -------------------------------------------------------
 * Send response to terminal
 * ------------------------------------------------------- */
static void CLI_Send(const char *message)
{
    DRV_UART_DMA_Write(message);
}


/* -------------------------------------------------------
 * Convert command to uppercase and remove spaces
 * ------------------------------------------------------- */
static void CLI_NormalizeCommand(char *command)
{
    uint16_t i;
    uint16_t start = 0U;
    uint16_t end;

    /* Convert to uppercase */
    for (i = 0U; command[i] != '\0'; i++)
    {
        command[i] = (char)toupper((unsigned char)command[i]);
    }

    /* Remove leading spaces */
    while (command[start] == ' ')
    {
        start++;
    }

    if (start > 0U)
    {
        memmove(command, &command[start],
                strlen(&command[start]) + 1U);
    }

    /* Remove trailing spaces */
    end = (uint16_t)strlen(command);

    while ((end > 0U) && (command[end - 1U] == ' '))
    {
        command[end - 1U] = '\0';
        end--;
    }
}


/* -------------------------------------------------------
 * Command handlers
 * ------------------------------------------------------- */
static void CLI_CommandHelp(void)
{
    CLI_Send(
        "\r\nAvailable commands:\r\n"
        "HELP           - Show available commands\r\n"
        "PING           - Test communication\r\n"
        "STATUS         - Show system status\r\n"
        "CLEAR          - Clear terminal\r\n"
        "GAUGE START    - Start battery monitoring\r\n"
        "GAUGE STOP     - Stop battery monitoring\r\n"
        "GET FW VERSION - Read firmware version\r\n"
        "GET CHEM ID    - Read chemistry ID\r\n"
    	"CELL STATUS    - Read Individual Cells\r\n"
        "\r\n"
    );
}


static void CLI_CommandPing(void)
{
    CLI_Send("\r\nPONG\r\n");
}


static void CLI_CommandStatus(void)
{
    CLI_Send(
        "\r\nSystem: READY\r\n"
        "UART: DMA\r\n"
        "CLI: READY\r\n"
        "\r\n"
    );
}


static void CLI_CommandClear(void)
{
    CLI_Send("\033[2J\033[H");
}


/* -------------------------------------------------------
 * Execute parsed command
 * ------------------------------------------------------- */
static void CLI_ExecuteCommand(char *command)
{
    CLI_NormalizeCommand(command);

    if (command[0] == '\0')
    {
        return;
    }

    if (strcmp(command, "HELP") == 0)
    {
        CLI_CommandHelp();
    }
    else if (strcmp(command, "PING") == 0)
    {
        CLI_CommandPing();
    }
    else if (strcmp(command, "STATUS") == 0)
    {
        CLI_CommandStatus();
    }
    else if (strcmp(command, "CLEAR") == 0)
    {
        CLI_CommandClear();
    }
    else if ((appCommandHandler != NULL) &&
             (appCommandHandler(command) == true))
    {
        /* Application command handled */
    }
    else
    {
        CLI_Send("\r\nERROR: Unknown command\r\n");
    }
}


/* -------------------------------------------------------
 * Initialize CLI
 * ------------------------------------------------------- */
void SVC_CLI_Init(void)
{
    cli_command_length = 0U;
    cli_command_overflow = false;

    memset(cli_command_buffer, 0, sizeof(cli_command_buffer));

    DRV_UART_DMA_Init();
}


/* -------------------------------------------------------
 * Process one received character
 * ------------------------------------------------------- */
static void CLI_ProcessCharacter(uint8_t data)
{
    /* Command completed */
    if ((data == '\r') || (data == '\n'))
    {
        if (cli_command_overflow)
        {
            CLI_Send("\r\nERROR: Command too long\r\n");
        }
        else if (cli_command_length > 0U)
        {
            cli_command_buffer[cli_command_length] = '\0';

            CLI_ExecuteCommand(cli_command_buffer);
        }

        /* Reset command buffer */
        cli_command_length = 0U;
        cli_command_overflow = false;

        memset(cli_command_buffer, 0,
               sizeof(cli_command_buffer));

        return;
    }

    /* Backspace support */
    if ((data == '\b') || (data == 0x7FU))
    {
        if ((!cli_command_overflow) &&
            (cli_command_length > 0U))
        {
            cli_command_length--;
            cli_command_buffer[cli_command_length] = '\0';
        }

        return;
    }

    /* Accept printable ASCII characters */
    if ((data >= 0x20U) && (data <= 0x7EU))
    {
        if (cli_command_length < (CLI_COMMAND_SIZE - 1U))
        {
            cli_command_buffer[cli_command_length] =
                (char)data;

            cli_command_length++;
        }
        else
        {
            cli_command_overflow = true;
        }
    }
}


/* -------------------------------------------------------
 * Main CLI processing function
 * ------------------------------------------------------- */
void SVC_CLI_Process(void)
{
    uint8_t rx_data[CLI_RX_CHUNK_SIZE];

    uint16_t received;
    uint16_t i;

    received = DRV_UART_DMA_Read(rx_data,
                            CLI_RX_CHUNK_SIZE);

    for (i = 0U; i < received; i++)
    {
        CLI_ProcessCharacter(rx_data[i]);
    }
}

