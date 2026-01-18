
window.Ont = {
	StrLogout	: "[<% multilang(LANG_LOGOUT); %>]",
	StrOntName	: "",
	StrOntModel	: "",

	StrLogoutHelp	: "<% multilang(LANG_CMCC_LOGOUT_HELP); %>",
	StrSaveHelp	: "<% multilang(LANG_CMCC_SAVE_HELP); %>",
	StrCancelHelp	: "<% multilang(LANG_CMCC_CANCEL_HELP); %>",
	StrPrivWeb	: "<% multilang(LANG_CMCC_PRIV_HELP); %>",
	LogoutTimeout	: 300000,

	dev_uplink_type : "",
	QuickAuto	: 0,
	SWVER		: "",
	SWHZ4VER	: "",
	mesh_support: 0,
	rtk_smart_support: 0,
	bandsteering_support:0,
	dot11k_support:0,
	dot11v_support:0,
	ft_support:0,
	
	LanNum		: 0,
	UsbNum		: 0,
	WifiNum		: 0,
	PotsNum		: 0,
	InterfaceNum : 0,
	SsidNum     : 0,

	Webdevicename: "",
	CurUserName : "CMCCAdmin",
	CurLoginUser	: 0,
	DisableTr069	: 0,
	DisableLoidCfg	: 0,
	ProvinceCode	: "",
	SsidWebControl  : 0,

	DHCP		: 1,
	PPPOE		: 2,
	STATIC_IP	: 3,

	VOIP		: 0x08,
	TR069		: 0x01,
	INTERNET	: 0x02,
	IPTV		: 0x04,

	LAN1		: 0x0001,
	LAN2		: 0x0002,
	LAN3		: 0x0004,
	LAN4		: 0x0008,
	SSID1		: 0x0100,
	SSID2		: 0x0200,
	SSID3		: 0x0400,
	SSID4		: 0x0800,
	SSID5		: 0x1000,
	SSID6		: 0x2000,
	SSID7		: 0x4000,
	SSID8		: 0x8000,

	ProtocolVer	: 3,

	Province	: [],

	InitProvince 	: function(){
		Ont.Province["EB"] = "<% multilang(LANG_PROVINCE_EB); %>";
		Ont.Province["EN"] = "<% multilang(LANG_PROVINCE_EN); %>";
		Ont.Province["HL"] = "<% multilang(LANG_PROVINCE_HL); %>";
		Ont.Province["NM"] = "<% multilang(LANG_PROVINCE_NM); %>";
		Ont.Province["JL"] = "<% multilang(LANG_PROVINCE_JL); %>";
		Ont.Province["JS"] = "<% multilang(LANG_PROVINCE_JS); %>";
		Ont.Province["LN"] = "<% multilang(LANG_PROVINCE_LN); %>";
		Ont.Province["SD"] = "<% multilang(LANG_PROVINCE_SD); %>";
		Ont.Province["SX"] = "<% multilang(LANG_PROVINCE_SX); %>";
		Ont.Province["TJ"] = "<% multilang(LANG_PROVINCE_TJ); %>";
		Ont.Province["AH"] = "<% multilang(LANG_PROVINCE_AH); %>";
		Ont.Province["FJ"] = "<% multilang(LANG_PROVINCE_FJ); %>";
		Ont.Province["GD"] = "<% multilang(LANG_PROVINCE_GD); %>";
		Ont.Province["GX"] = "<% multilang(LANG_PROVINCE_GX); %>";
		Ont.Province["HI"] = "<% multilang(LANG_PROVINCE_HI); %>";
		Ont.Province["HB"] = "<% multilang(LANG_PROVINCE_HB); %>";
		Ont.Province["HN"] = "<% multilang(LANG_PROVINCE_HN); %>";
		Ont.Province["SH"] = "<% multilang(LANG_PROVINCE_SH); %>";
		Ont.Province["ZJ"] = "<% multilang(LANG_PROVINCE_ZJ); %>";
		Ont.Province["JX"] = "<% multilang(LANG_PROVINCE_JX); %>";
		Ont.Province["NX"] = "<% multilang(LANG_PROVINCE_NX); %>";
		Ont.Province["QH"] = "<% multilang(LANG_PROVINCE_QH); %>";
		Ont.Province["SC"] = "<% multilang(LANG_PROVINCE_SC); %>";
		Ont.Province["GS"] = "<% multilang(LANG_PROVINCE_GS); %>";
		Ont.Province["GZ"] = "<% multilang(LANG_PROVINCE_GZ); %>";
		Ont.Province["SN"] = "<% multilang(LANG_PROVINCE_SN); %>";
		Ont.Province["CQ"] = "<% multilang(LANG_PROVINCE_CQ); %>";
		Ont.Province["YN"] = "<% multilang(LANG_PROVINCE_YN); %>";
		Ont.Province["XZ"] = "<% multilang(LANG_PROVINCE_XZ); %>";
		Ont.Province["XJ"] = "<% multilang(LANG_PROVINCE_XJ); %>";
		Ont.Province["BJ"] = "<% multilang(LANG_PROVINCE_BJ); %>";
	},

	MainMenu	: [

	{
		"id": "quickset",
		"show": "6",
		"text": "<% multilang(LANG_MENU_QUICKSETUP); %>",
		"submenu": [
			{"id": "quick_register", "show": "6", "text": "<% multilang(LANG_MENU_QUICK_REGISTER); %>"},
			{"id": "quick_wan", "show": "6", "text": "<% multilang(LANG_MENU_QUICK_WAN); %>"},
			{"id": "quick_voip", "show": "6", "text": "<% multilang(LANG_MENU_QUICK_VOIP); %>"},
			{"id": "quick_wifi", "show": "6", "text": "<% multilang(LANG_MENU_QUICK_WIFI); %>"}
		]
	},
	{
		"id": "status",
		"show": "7",
		"text": "<% multilang(LANG_MENU_STATUS); %>",
		"submenu": [
			{"id": "devinfo", "show": "7", "text":"<% multilang(LANG_MENU_STATUS_DEVICEINFO); %>"},
			{"id": "wanstatus", "show": "7", "text": "<% multilang(LANG_MENU_STATUS_WANSTATUS); %>"},
			{"id": "laninfo", "show": "7", "text": "<% multilang(LANG_MENU_STATUS_LANINFO); %>"},
			{"id": "voipinfo", "show": "7", "text": "<% multilang(LANG_MENU_STATUS_VOIPINFO); %>"},
			{"id": "tr069info", "show": "6", "text": "<% multilang(LANG_MENU_STATUS_TR069INFO); %>"}
		]
	},

	{
		"id": "network",
		"show": "7",
		"text": "<% multilang(LANG_MENU_NETWORK); %>",
		"submenu": [
			{"id": "wan", "show": "6", "text":"<% multilang(LANG_MENU_NETWORK_WAN); %>"},
			{"id": "quickwifi", "show": "7", "text":"<% multilang(LANG_MENU_NETWORK_QUICKWIFI); %>"},
			{"id": "vpn", "show": "7", "text":"<% multilang(LANG_MENU_NETWORK_VPN); %>"},
			{"id": "dhcp", "show": "7", "text": "<% multilang(LANG_MENU_NETWORK_LAN); %>"},
			{"id": "pvm", "show": "6", "text":"<% multilang(LANG_MENU_NETWORK_PVM); %>"},
			{"id": "wifi", "show": "7", "text": "<% multilang(LANG_MENU_NETWORK_WIFI); %>"},
			{"id": "wifi5g", "show": "7", "text": "<% multilang(LANG_MENU_NETWORK_WIFI5G); %>"},
			{"id": "wifi_mesh", "show": "7", "text": "<% multilang(LANG_MENU_NETWORK_WIFIMESH); %>"},
			{"id": "wifi_ft", "show": "7", "text": "<% multilang(LANG_MENU_NETWORK_WIFIFT); %>"},
			{"id": "ip_qos", "show": "7", "text": "<% multilang(LANG_MENU_NETWORK_IPQOS); %>"},
			{"id": "route", "show": "6", "text": "<% multilang(LANG_MENU_NETWORK_ROUTE); %>"},
			{"id": "internet", "show": "0", "text": "<% multilang(LANG_MENU_NETWORK_INTERNET); %>"},			
			{"id": "mac_clone", "show": "0", "text": "<% multilang(LANG_MENU_NETWORK_MACCLONE); %>"}
		]
	},

	{
		"id": "security",
		"show": "7",
		"text": "<% multilang(LANG_MENU_SECURITY); %>",
		"submenu": [
			{"id": "url_filter", "show": "7", "text": "<% multilang(LANG_MENU_SECURITY_URLFILTER); %>"},
			{"id": "firewall", "show": "7", "text": "<% multilang(LANG_MENU_SECURITY_FIREWALL); %>"},
			{"id": "mac_filter", "show": "7", "text": "<% multilang(LANG_MENU_SECURITY_MACFILTER); %>"},
			{"id": "ip_filter", "show": "7", "text": "<% multilang(LANG_MENU_SECURITY_IPFILTER); %>"},
			{"id": "eth_filter", "show": "0", "text": "<% multilang(LANG_MENU_SECURITY_ETHFILTER); %>"}
		]
	},

	{
		"id": "application",
		"show": "7",
		"text": "<% multilang(LANG_MENU_APPLICATION); %>",
		"submenu": [
			{"id": "nat", "show": "7", "text": "<% multilang(LANG_MENU_APPLICATION_NAT); %>"},
			{"id": "ddns", "show": "7", "text": "<% multilang(LANG_MENU_APPLICATION_DDNS); %>"},
			{"id": "upnp", "show": "7", "text": "<% multilang(LANG_MENU_APPLICATION_UPNP); %>"},
			{"id": "voip", "show": "6", "text": "<% multilang(LANG_MENU_APPLICATION_VOIP); %>"},
			{"id": "igmp", "show": "7", "text": "<% multilang(LANG_MENU_APPLICATION_IGMP); %>"},
			{"id": "mld", "show": "7", "text": "<% multilang(LANG_MENU_APPLICATION_MLD); %>"},
			{"id": "usb", "show": "0", "text": "<% multilang(LANG_MENU_APPLICATION_USB); %>"},
			{"id": "portal_url", "show": "0", "text": "<% multilang(LANG_MENU_APPLICATION_PORTAL); %>"}
		]
	},

	{
		"id": "admin",
		"show": "7",
		"text": "<% multilang(LANG_MENU_ADMIN); %>",
		"submenu": [
			{"id": "user", "show": "7", "text": "<% multilang(LANG_MENU_ADMIN_USER); %>"},
			{"id": "tr069", "show": "6", "text": "<% multilang(LANG_MENU_ADMIN_TR069); %>"},
			{"id": "device", "show": "7", "text": "<% multilang(LANG_MENU_ADMIN_DEVICE); %>"},
			{"id": "ntp", "show": "7", "text": "<% multilang(LANG_MENU_ADMIN_NTP); %>"},
			{"id": "log", "show": "6", "text": "<% multilang(LANG_MENU_ADMIN_LOG); %>"},
			{"id": "language", "show": "7", "text": "<% multilang(LANG_MENU_ADMIN_LANG); %>"},
			{"id": "slid", "show": "0", "text": "<% multilang(LANG_MENU_ADMIN_SLID); %>"},
			{"id": "usb_restore", "show": "0", "text": "<% multilang(LANG_MENU_ADMIN_USB_RESTORE); %>"},
			{"id": "service", "show": "0", "text": "<% multilang(LANG_MENU_ADMIN_SERVICE); %>"}
		]
	},

	{
		"id": "diagnosis",
		"show": "7",
		"text": "<% multilang(LANG_MENU_DIAGNOSIS); %>",
		"submenu": [
			{"id": "diag", "show": "7", "text": "<% multilang(LANG_MENU_DIAGNOSIS_NETWORK); %>"}
		]
	},

	{
		"id": "help",
		"show": "7",
		"text": "<% multilang(LANG_MENU_HELP); %>",
		"submenu": [
			{"id": "help_quick", "show": "6", "text": "<% multilang(LANG_MENU_HELP_QUICK); %>"},
			{"id": "help_status", "show": "7", "text": "<% multilang(LANG_MENU_HELP_STATUS); %>"},
			{"id": "help_network", "show": "7", "text": "<% multilang(LANG_MENU_HELP_NETWORK); %>"},
			{"id": "help_security", "show": "7", "text": "<% multilang(LANG_MENU_HELP_SECURITY); %>"},
			{"id": "help_application", "show": "6", "text": "<% multilang(LANG_MENU_HELP_APPLOCATION); %>"},
			{"id": "help_admin", "show": "7", "text": "<% multilang(LANG_MENU_HELP_ADMIN); %>"},
			{"id": "help_diagnosis", "show": "6", "text": "<% multilang(LANG_MENU_HELP_DIAGNOSIS); %>"},
			{"id": "about", "show": "0", "text": "<% multilang(LANG_MENU_HELP_ABOUT); %>"},
			{"id": "contact", "show": "0", "text": "<% multilang(LANG_MENU_HELP_CONTACT); %>"}
		]
	},

	{
		"id": "pluginmgr",
		"show": "7",
		"text": "<% multilang(LANG_MENU_PLUGIN); %>",
		"submenu": [
			{"id": "pluginmanager", "show": "7", "text": "<% multilang(LANG_MENU_PLUGIN_ADMIN); %>"}
		]
	}

	]
};
