<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">


</style>

<script type="text/javascript">

var devinfo = {
	dev_name	: "",
	dev_id		: "",
	hw_ver		: "",
	sw_ver		: "",
	eqsn		: "",
	dev_runtime	: "",
	mac			: "",
	eth_state	: ""
};

var WanStatus = {
	WanList : []
};

<% initProductInfo(); %>
var VoipInfo = {
	VoipType		: "",
	POTSCount		: 0,
	VoipList		: [],
	accountList		: [] 
};
var ethers = new Array();
<% listWanStatistics(); %>

var mode_list	= ["<% multilang(LANG_BRIDGE); %>", "DHCP", "PPPoE", "<% multilang(LANG_STATIC_IP); %>", "PPPoE"];
var status_list	= ["<% multilang(LANG_LINK_DOWN); %>", "<% multilang(LANG_LINK_UP); %>", "<% multilang(LANG_CONNECTING); %>", "<% multilang(LANG_CONNECT_MODE); %>"];
var voip_status_list = new Array("<% multilang(LANG_NOT_REGISTERED); %>", "<% multilang(LANG_REGISTERED); %>", "<% multilang(LANG_REGISTER_FAIL); %>");

devinfo.mac = "<% getInfo("elan_mac_addr"); %>";
devinfo.dev_name = "<% getInfo("devModel"); %>";
devinfo.dev_id   = "<% getInfo("devId"); %>";
devinfo.eqsn     = "<% getInfo("manufacture"); %>";
devinfo.hw_ver   = "<% getInfo("hdVer"); %>";
devinfo.sw_ver   = "<% getInfo("stVer"); %>";
devinfo.dev_runtime = "<% getInfo("uptime"); %>";
if(wanPhyType)
	devinfo.eth_state = "PON<% multilang(LANG_TUPSTREAM); %>";
else
	devinfo.eth_state = "<% multilang(LANG_ETHERNET_UPLINK); %>";

<% listWanStatus(); %>


VoipInfo.POTSCount= <%voip_e8c_get("max_voip_ports");%>;
VoipInfo.VoipType="sip";
<%voip_e8c_get("voip_reg_info");%>
<%voip_e8c_get("voip_accountList_info");%>


</script>
<link rel="stylesheet" href="style/theme.blue.min.css">
<script type="text/javascript" src='js/jquery.tablesorter.js'></script>
<script type="text/javascript">
//<![CDATA[
$(function() {

	// initial sort set using sortList option
	$(".table1").tablesorter({
		theme : 'blue',
		// sort on the first column and second column in ascending order
		sortList: [[1,0]],
	});

	// initial sort set using data-sortlist attribute (see HTML below)
	$(".table2").tablesorter({
		theme : 'blue',
		widgets: ['zebra', 'staticRow']
	});

});
Ont.CurMainMenu = "status";
Ont.CurSubMenu = "devinfo";

function WebInit()
{
	$("#div_save").hide();

	var webdevicename=Ont.Webdevicename + "<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
	$("#dev_runtime").html(devinfo.dev_runtime);
	
	$("#dev_uplink_type").html(Ont.dev_uplink_type);
	$("#dev_name").html(devinfo.dev_name.replace("/(^_*)|(_*$)/g", ""));
	$("#dev_id").html(devinfo.dev_id);
	$("#eqsn").html(devinfo.eqsn);
	$("#hw_ver").html(devinfo.hw_ver.replace("/(^_*)|(_*$)/g", ""));
	$("#sw_ver").html(devinfo.sw_ver);
	$("#mac").html(devinfo.mac);
	$("#ethstate").show();
	$("#wan_status").show();
	$("#eth_state").html(devinfo.eth_state);
}


function showWANStatusTableSub()
{
	var tableSub = "";
	tableSub += "<table id=\"WANStatusTableSub\" class=\"x_table\">";
	tableSub += "<tr>";
	tableSub += "<th style=\"width: 27%;\"><% multilang(LANG_CONNECT_NAME); %></th>";
	tableSub += "<th style=\"width: 13%;\">NAT</th>";
	tableSub += "<th style=\"width: 20%;\"><% multilang(LANG_STATUS); %></th>";
	tableSub += "<th style=\"width: 20%;\"><% multilang(LANG_IP_ADDRESS); %></th>";
	tableSub += "<th style=\"width: 20%;\"><% multilang(LANG_SUBNET_MASK); %></th>";
	tableSub += "</tr>";
	tableSub += "</table>";

	$("#WanListTableContainerSub").html(tableSub);

	$.each(WanStatus.WanList, function(wi, wv) {
		if (wv.ip_ver == 2) {
			return true;
		}

		var rowSub = $("#WANStatusTableSub").get(0).insertRow($("#WANStatusTableSub").get(0).rows.length);
		var cname = rowSub.insertCell(0);
		var natEnable = rowSub.insertCell(1);
		var clink = rowSub.insertCell(2);
		var caddr = rowSub.insertCell(3);		
		var cmask = rowSub.insertCell(4);

		cname.innerHTML = wv.name;
		natEnable.innerHTML =  (0 != wv.nat)?"<% multilang(LANG_ENABLE); %>":"<% multilang(LANG_DISABLE); %>";

		if (0 != wv.cmode) {
			if("up" == wv.ip_state)
				clink.innerHTML = "Connected";
			else if("connecting" == wv.ip_state)
				clink.innerHTML = "Connecting";
			else
				clink.innerHTML = wv.ip_state;
			caddr.innerHTML = wv.ipv4_ip;
			cmask.innerHTML = wv.ipv4_mask;
		}
	});

	RecalcDynamicTableHeight("WANStatusTableSub");
}

function showWANStatusTable()
{
	var table = "";
	table += "<table id=\"WANStatusTable\" class=\"x_table\">";
	table += "<tr>";
	table += "<th style=\"width: 27%;\"><% multilang(LANG_CONNECT_NAME); %></th>";
	table += "<th style=\"width: 16%;\"><% multilang(LANG_INTERFACE); %></th>";
	table += "<th style=\"width: 17%;\"><% multilang(LANG_TYPE); %></th>";
	table += "<th style=\"width: 20%;\">VlanMuxId</th>";
	table += "<th style=\"width: 20%;\">Vlan8021p</th>";
	table += "</tr>";
	table += "</table>";

	$("#WanListTableContainer").html(table);

	$.each(WanStatus.WanList, function(wi, wv) {
		if (wv.ip_ver == 2) {
			return true;
		}

		var row = $("#WANStatusTable").get(0).insertRow($("#WANStatusTable").get(0).rows.length);
		var cname = row.insertCell(0);
		var intfname = row.insertCell(1);
		var cmode = row.insertCell(2);
		var muxId = row.insertCell(3);
		var vlanPrio = row.insertCell(4);

		cname.innerHTML = wv.name;
		intfname.innerHTML = wv.intf_name;
		if(-1 == wv.vlan_pbit)
			vlanPrio.innerHTML = "<% multilang(LANG_ELINK_DISABLE); %>";
		else
			vlanPrio.innerHTML = wv.vlan_pbit;
		if(1 == wv.vlan_enable)
			muxId.innerHTML = wv.vlan_vid;
		else
			muxId.innerHTML = "<% multilang(LANG_ELINK_DISABLE); %>";

		if (0 == wv.cmode) {
			cmode.innerHTML = "<% multilang(LANG_BRIDGE); %>";
		} else {
			if(1 == wv.cmode)
			{
				if(0 == wv.ip_mode)
					cmode.innerHTML = "<% multilang(LANG_STATIC_IP); %>";
				else
					cmode.innerHTML = "DHCP";
			}
			else if(2 == wv.cmode)
				cmode.innerHTML = "PPPoE";
		}

	});

	RecalcDynamicTableHeight("WANStatusTable");
}

function showVOIPStatusTable(){
	var TR = "";
	TR += '<table id="VOIPStatusTable" class="x_table" width="450">\n';
	TR += '<tr>\n';
	TR += '<th><% multilang(LANG_LINE); %></th>\n';
	TR += '<th><% multilang(LANG_REGISTER_STATUS); %></th>\n';
	TR += '<th><% multilang(LANG_FAIL_REASON); %></th>\n';
	TR += '<th><% multilang(LANG_PHONE_NUMBER); %></th>\n';
	TR += '</tr>\n';
	for (var i = 0; i < VoipInfo.POTSCount; i++)
	{
		TR += '<tr>\n';
		TR += '<td><% multilang(LANG_LINE); %>' + (i+1) + '</td>';
		TR += '<td>' + VoipInfo.VoipList[i].State + '</td>';
		TR += '<td>' + VoipInfo.VoipList[i].error + '</td>';
		TR += '<td>' + VoipInfo.accountList[i].Num + '</td>';
		TR += '</tr>\n';
	}
	TR += '</table>'
	$("#voip_bussiness_info").html(TR);
	RecalcDynamicTableHeight("VOIPStatusTable");
}

//]]>
</script>

<script type="text/javascript">

$(function() {
	if (window.top.location.href == window.location.href)
	{
		window.location.href = "/index.html";
		return;
	}

	$.each(Ont.MainMenu, function(mi, mv){
		if (mv.id == Ont.CurMainMenu)
		{
			/*
			if (mv.id == "help")
			{
				initHelpMenu(mv.submenu);
			}
			*/
			$.each(mv.submenu, function(smi, smv){
				if (smv.id == Ont.CurSubMenu)
				{
					if (!isSubMenuShow(smv))
					{
						window.top.location.href = "/admin/login.asp";
					}
					return false;
				}
			});
			return false;
		}
	});

	window.Ont.InitProvince();

	WriteMainMenu();
	WriteSubMenu();
	WebInit();
	initMainContent();

	$S("XWebPageName", Ont.CurSubMenu);
	//$("#XForm").attr("action", "/GponForm/" + Ont.CurSubMenu + "_Form");

	setTimeout(function(){window.top.location.href = "logout.html";}, Ont.LogoutTimeout);
	
	$("#logout").click(function() {
		window.top.location.href = "logout.html";
	});
	
	$("#btn_cancel").click(function() {
		onCancel();
	});

	$("#login_username").html(Ont.CurUserName);
	$("#logout").html(Ont.StrLogout);
	//$("#ont_name").html(Ont.StrOntName);
	//$("#ont_model").html(Ont.StrOntModel.replace("/(^_*)|(_*$)/g", ""));

	$(".x_table tr:nth-child(even)").addClass("even");
	$(".x_table tr:nth-child(odd)").addClass("odd");
	var webdevicename=Ont.Webdevicename + "<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
	$("#device_name").html(webdevicename);
});

function onCancel()
{
	window.location.reload();
}

</script>
</head>
<body id="x_root_body">

<div id="header">
	<div id="logo"></div>
	<div id="header_info">
		<div id="dev_info"><% multilang(LANG_TERM_MODEL); %>：<span id="device_name"></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME); %>，<span id="login_username">admin</span>
		<a href="#" id="logout"></a>
		</div>
	</div>
</div>

<div id="menu">
	<div id="main_menu"></div>
</div>

<div id="container">

<div id="nav">
	<div id="nav_header"></div>
	<div id="sub_menu"></div>
</div>

<div id="maincontent">

<div id="content">

<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_BASIC_INFO); %>", "dev_basic");</script>
<div id="x_dev_basic" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_BASIC_INFO); %></div>
<div class="x_form_area">
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DEVICE_CONNECT_TYPE); %>：</li>
		<li class="x_form_input" id="dev_uplink_type"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DEVICE_MODEL_1); %>：</li>
		<li class="x_form_input" id="dev_name"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_VENDOR_MODEL); %>：</li>
		<li class="x_form_input" id="eqsn"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DEVICE_TAG_NUM); %>：</li>
		<li class="x_form_input" id="dev_id"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_HARDWARE_VERSION); %>：</li>
		<li class="x_form_input" id="hw_ver"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_FIRMWARE_VERSION); %>：</li>
		<li class="x_form_input" id="sw_ver"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DEVICE); %>MAC：</li>
		<li class="x_form_input" id="mac"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_UPTIME); %>：</li>
		<li class="x_form_input" id="dev_runtime"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_CURRENT_UPLINNK); %>：</li>
		<li class="x_form_input" id="eth_state"></li>
	</ul>
</div>

</div>

<script type="text/javascript">WriteMainTitle(wanPhyType?"<% multilang(LANG_PON_SIDE_STATUS); %>":"<% multilang(LANG_WAN_SIDE_STATUS); %>", "wan_status");</script>
<div id="x_wan_status" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_WAN_SIDE_STATUS); %></div>
<div class="x_form_area">
<script type="text/javascript">
WriteDynamicTable("", "WanListTableContainer");
WriteDynamicTable("", "WanListTableContainerSub");
showWANStatusTable();
showWANStatusTableSub();
</script>

</div>
<div class="x_sub_title"><% multilang(LANG_WAN_SIDE_STATUS); %><% multilang(LANG_INFO_STATISTICS); %></div>
	<table id="lstwan_stat" class="tablesorter table1 x_table" border="1" cellpadding="1" cellspacing="1" width="100%">
		<thead>
			<tr class="tr" align="center" nowrap>
				<th class="x_td1"><% multilang(LANG_CONNECT_NAME); %></th>
				<th class="x_td1">Vlan</th>
				<th class="x_td1"><% multilang(LANG_PACKETS_RECEIVED); %></th>
				<th class="x_td1"><% multilang(LANG_RECIEVE_BYTES); %></th>
				<th class="x_td1"><% multilang(LANG_PACKETS_SENT); %></th>
				<th class="x_td1"><% multilang(LANG_TRANSMIT_BYTES); %></th>
			</tr>
		</thead>
		<tbody>
			<% show_wan_staticis(); %>
		</tbody>
	</table>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_VOIP_PORT_STATUS); %>", "voip_info");</script>
<div id="x_voip_info" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_VOIP_PORT_STATUS); %></div>
<div class="x_form_area">
<script type="text/javascript">
WriteDynamicTable("", "voip_bussiness_info");
showVOIPStatusTable();
</script> 
</div>

</div>


<div id="div_save" class="x_form_save">
	<input type="button" id="btn_save" class="btn_save" value="确定" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="取消" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


