#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "esp_console.h"
#include "esp_err.h"
#include "wifi_polluter_control.h"

extern uint32_t wifi_scan_interval_ms;
extern uint32_t mac_address_change_interval_ms;
extern uint16_t wifi_max_records;
extern uint8_t spam_count_per_station;
extern bool print_spam;
extern bool create_fake_aps;

static bool parse_bool_arg(const char *arg, bool *value)
{
    if(strcmp(arg, "on") == 0 || strcmp(arg, "true") == 0 || strcmp(arg, "1") == 0){
        *value = true;
        return true;
    }

    if(strcmp(arg, "off") == 0 || strcmp(arg, "false") == 0 || strcmp(arg, "0") == 0){
        *value = false;
        return true;
    }

    return false;
}

static int cmd_conf(int argc, char **argv)
{
    if(argc < 3){
        printf("Usage:\n");
        printf("  conf get <var>\n");
        printf("  conf set <var> <value>\n");
        return 1;
    }

    const char *op = argv[1];
    const char *var = argv[2];

    if(strcmp(op, "get") == 0){
        if(strcmp(var, "scan_interval_ms") == 0){
            printf("%lu\n", (unsigned long)wifi_scan_interval_ms);
            return 0;
        }

        if(strcmp(var, "mac_addr_change_interval") == 0){
            printf("%lu\n", (unsigned long)mac_address_change_interval_ms);
            return 0;
        }

        if(strcmp(var, "max_records") == 0){
            printf("%u\n", wifi_max_records);
            return 0;
        }

        if(strcmp(var, "spam_count") == 0){
            printf("%u\n", spam_count_per_station);
            return 0;
        }

        if(strcmp(var, "print_spam") == 0){
            printf("%s\n", print_spam ? "on" : "off");
            return 0;
        }

        if(strcmp(var, "create_fake_aps") == 0){
            printf("%s\n", create_fake_aps ? "on" : "off");
            return 0;
        }

        printf("Unknown config var: %s\n", var);
        return 1;
    }

    if(strcmp(op, "set") == 0){
        if (argc < 4) {
            printf("Usage: conf set <var> <value>\n");
            return 1;
        }

        unsigned long value = strtoul(argv[3], NULL, 10);

        if(strcmp(var, "scan_interval_ms") == 0){
            wifi_scan_interval_ms = value;
            printf("scan_interval_ms = %lu\n", (unsigned long)wifi_scan_interval_ms);
            return 0;
        }

        if(strcmp(var, "mac_addr_change_interval") == 0){
            mac_address_change_interval_ms = value;
            printf("mac_addr_change_interval = %lu\n", (unsigned long)mac_address_change_interval_ms);
            return 0;
        }

        if(strcmp(var, "max_records") == 0){
            wifi_max_records = value;
            printf("max_records = %u\n", wifi_max_records);
            return 0;
        }

        if(strcmp(var, "spam_count") == 0){
            spam_count_per_station = value;
            printf("spam_count = %u\n", spam_count_per_station);
            return 0;
        }
        
        if(strcmp(var, "print_spam") == 0){
            bool parsed_value = false;
            if(!parse_bool_arg(argv[3], &parsed_value)){
                printf("Usage: conf set print_spam <on|off|true|false|1|0>\n");
                return 1;
            }

            print_spam = parsed_value;
            printf("print_spam = %s\n", print_spam ? "on" : "off");
            return 0;
        }

        if(strcmp(var, "create_fake_aps") == 0){
            bool parsed_value = false;
            if(!parse_bool_arg(argv[3], &parsed_value)){
                printf("Usage: conf set create_fake_aps <on|off|true|false|1|0>\n");
                return 1;
            }

            create_fake_aps = parsed_value;
            printf("create_fake_aps = %s\n", create_fake_aps ? "on" : "off");
            return 0;
        }

        printf("Unknown config var: %s\n", var);
        return 1;
    }

    printf("Unknown conf command: %s\n", op);
    return 1;
}

static int cmd_print(int argc, char **argv)
{
    if(argc < 2){
        printf("Usage:\n");
        printf("    print spam\n");
        printf("    print spam on\n");
        printf("    print spam off\n");
        return 1;
    }

    const char *target = argv[1];

    if(strcmp(target, "spam") != 0){
        printf("Unknown print target: %s\n", target);
        return 1;
    }

    if(argc == 2 || strcmp(argv[2], "status") == 0){
        printf("print spam: %s\n", print_spam ? "on" : "off");
        return 0;
    }

    bool value = false;
    if(!parse_bool_arg(argv[2], &value)){
        printf("Usage: print spam <on|off>\n");
        return 1;
    }

    print_spam = value;
    printf("print spam: %s\n", print_spam ? "on" : "off");
    return 0;
}

static int cmd_cca(int argc, char **argv){
    if(argc <= 1){
        printf("Usage:\n");
        printf("    cca\n");
        printf("    cca on\n");
        printf("    cca off\n");
        return 1;
    }

    const char *val = argv[1];

    if(strcmp(val, "on") == 0){
        enable_cca();
        printf("Enabled CCA\n");
        return 0;
    }

    if(strcmp(val, "off") == 0){
        disable_cca();
        printf("Disaled CCA\n");
        return 0;
    }

    printf("Unknown config val: %s\n", val);
    return 1;
}

static int cmd_start(int argc, char **argv){
    set_polluter_running_state(true);
    printf("Started!\n");
    return 0;
}

static int cmd_stop(int argc, char **argv){
    set_polluter_running_state(false);
    printf("Stopped!\n");
    return 0;
}

static int cmd_status(int argc, char **argv){
    printf(is_polluter_running() ? "Status: running\n" : "Status: idle\n");
    return 0;
}

static void register_console_commands(void)
{
    const esp_console_cmd_t start_cmd = {
        .command = "start",
        .help = "Start WiFi polluter task",
        .hint = NULL,
        .func = &cmd_start,
    };

    const esp_console_cmd_t stop_cmd = {
        .command = "stop",
        .help = "Stop WiFi polluter task",
        .hint = NULL,
        .func = &cmd_stop,
    };

    const esp_console_cmd_t status_cmd = {
        .command = "status",
        .help = "Show WiFi polluter task state",
        .hint = NULL,
        .func = &cmd_status,
    };

    const esp_console_cmd_t conf_cmd = {
        .command = "conf",
        .help = "Get or set configuration values",
        .hint = NULL,
        .func = &cmd_conf,
    };

    const esp_console_cmd_t cca_cmd = {
        .command = "cca",
        .help = "Enable or disable WiFi's clear channel assessment (CCA)",
        .hint = NULL,
        .func = &cmd_cca,
    };

    const esp_console_cmd_t print_cmd = {
        .command = "print",
        .help = "Configure runtime print output",
        .hint = NULL,
        .func = &cmd_print,
    };

    ESP_ERROR_CHECK(esp_console_cmd_register(&start_cmd));
    ESP_ERROR_CHECK(esp_console_cmd_register(&stop_cmd));
    ESP_ERROR_CHECK(esp_console_cmd_register(&status_cmd));
    ESP_ERROR_CHECK(esp_console_cmd_register(&conf_cmd));
    ESP_ERROR_CHECK(esp_console_cmd_register(&cca_cmd));
    ESP_ERROR_CHECK(esp_console_cmd_register(&print_cmd));
}

void start_console(void)
{
    esp_console_repl_t *repl = NULL;
    esp_console_repl_config_t repl_config = ESP_CONSOLE_REPL_CONFIG_DEFAULT();
    repl_config.prompt = "esp32>";
    repl_config.max_cmdline_length = 256;

#if CONFIG_ESP_CONSOLE_UART
    esp_console_dev_uart_config_t hw_config = ESP_CONSOLE_DEV_UART_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_console_new_repl_uart(&hw_config, &repl_config, &repl));
#elif CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG
    esp_console_dev_usb_serial_jtag_config_t hw_config = ESP_CONSOLE_DEV_USB_SERIAL_JTAG_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_console_new_repl_usb_serial_jtag(&hw_config, &repl_config, &repl));
#endif

    ESP_ERROR_CHECK(esp_console_register_help_command());
    register_console_commands();

    ESP_ERROR_CHECK(esp_console_start_repl(repl));
}
