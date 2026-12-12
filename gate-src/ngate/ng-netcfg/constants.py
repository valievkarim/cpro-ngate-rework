class NetCfgConstants:
    DHCP = 'dhcp'
    STATIC = 'static'
    MANUAL = 'manual'
    VLAN = 'vlan'
    DISABLE = 'disable'

    BACK_TO_MAIN_MENU = 'back'
    NETWORK_CONFIG = 'View network config'
    CONFIGURE_INTERFACES = 'Configure interfaces'
    SELECT_MANAGEMENT_INTERFACE = 'Select management interface'

    RESTART_NGNIX = 'Restart ngnix'
    RESTART_NETWORK = 'Restart network'

    TXT_BACKGROUND_TITLE = 'Network Interface Configuration'
    TXT_ERR_ROOT_REQUIRED = 'root privileges required'
    TXT_NETWORK_CFG_SUCCESS = 'Network configuration completed successfully!\n\n'
    TXT_NETWORK_CFG_ERROR = 'Error occured while configuring network interface!\n\n'
    TXT_WELCOME_TITLE = 'Welcome to interfaces configuration!\n\nThis tool helps you to set up your network interfaces.'
    TXT_SELECT_INTERFACE = 'Press Space to select'
    TXT_SELECT_SOURCE = 'Select address source'
    TXT_SELECT_MAIN_MENU = 'Select an option'
    TXT_MESSAGE_DHCP = 'Configuring for DHCP provided address...'
    TXT_MESSAGE_STATIC = 'Configuring for static IP address...'
    TXT_MESSAGE_VLAN = 'Configuring VLAN interface'
    TXT_MESSAGE_ERROR = r'\Zb\Z1Error: %s\n\n\Z0Please try again.'
    TXT_MESSAGE_DISABLE = 'Disabling selected interface...'
    TXT_CONFIG_STATIC_TITLE = 'Provide the values for static IP configuration'
    TXT_SELECT_INTERFACE_CONF = 'Select type of interface configuration'
    TXT_VIEW_NETWORK_CONF = 'List of available interfaces and their options'
    TXT_NO_ADAPTERS_DETECTED = 'No network adapters were detected. There is nothing to configure'

    # Types of configured interfaces
    ISMANAGEMENT = 0
