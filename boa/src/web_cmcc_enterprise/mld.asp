
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">

var igmp = {
	snoopingEnable 		: "",
	proxyEnable			: "",
	MLDsnoopingEnable 	: "",
	MLDproxyEnable		: "",
};

<% initProductInfo(); %>

<% initPage("igmpsnoopingEnterprise"); %>
var rules = new Array();
with(rules){<% MLDProxyList(); %>}

</script>

<script type="text/javascript">

Ont.CurMainMenu = "application";
Ont.CurSubMenu  = "igmp";

function on_chkclick(obj, idx, ifidx)
{
	var cb = document.forms[1].cb;

	var idxString = idx.toString();
	var ifidxString = ifidx.toString();
	for (var i = 0; i < cb.length; i++) {
		cb[i].checked = false;
	}
	
	if(document.forms[1].checkedIdx.value == ifidxString)
	{
		document.forms[1].checkedIdx.value = "65535";
	}
	else
	{
		document.forms[1].checkedIdx.value = ifidxString;
		cb[idx].checked = true;
	}
	
}

function WebInit()
{
	sji_docinit(document);
	$("#MLDsnooping").attr("checked", (igmp.MLDsnoopingEnable == "1")?true:false);
	document.forms[1].checkedIdx.value = "65535";
	
	if(rulelst.rows)
	{
		while(rulelst.rows.length > 1) 
			rulelst.deleteRow(1);
	}
	
	for(var i = 0; i < rules.length; i++)
	{
		var row = rulelst.insertRow(i + 1);
		
		row.nowrap = true;
		row.vAlign = "top";
		row.align = "center";
		
		rules[i].dirty = true;
		
		var cell = row.insertCell(0);
		cell.innerHTML = rules[i].ifName;
		cell = row.insertCell(1);
		if(rules[i].enable)
		{
			document.forms[1].checkedIdx.value = rules[i].ifidx.toString();
			cell.innerHTML = "<input name=\"cb\" type=\"checkbox\" onClick=\"on_chkclick(this, " + i + "," + rules[i].ifidx + ");\" checked>";
		}
		else
			cell.innerHTML = "<input name=\"cb\" type=\"checkbox\" onClick=\"on_chkclick(this, " + i + "," + rules[i].ifidx + ");\">";
	}
	RecalcHelpHeight();
	
}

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
	var webdevicename=Ont.Webdevicename + " <% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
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
		<div id="user_info"><% multilang(LANG_WELCOME); %>，<span id="login_username"></span>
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
<div id="errmessage" class="x_message"></div>
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />




<script type="text/javascript">WriteMainTitle("MLD SNOOPING", "mld_snooping");</script>
<div id="x_mld_snooping" class="x_main_content">
<form id="form" action="/boaform/mld_Form" method=POST name="mldsnoop">
<div class="x_sub_title">MLD Snooping <% multilang(LANG_CONFIGURATION); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('开启MLD SNOOPING');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %> MLD SNOOPING：</li>
		<li class="x_form_input">
			<input id="MLDsnooping" name="MLDsnooping" type="checkbox"/> 
		</li>
	</ul>
</div>
<div id="div_save" class="x_form_save">
	<input type="hidden" name="submit-url" value="/mld.asp">
	<input type="submit" id="btn_save_snoop" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel_snoop" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" onClick="reFresh()" />
</div>
</form>

</div>

<script type="text/javascript">WriteMainTitle("MLD PROXY", "mld_proxy");</script>
<div id="x_mld_proxy" class="x_main_content">
<form id="proxyForm" action="/boaform/mld_proxy_Form" method=POST name="igmpsnoop">

<div class="x_sub_title"><% multilang(LANG_MLD_PROXY_SETTING); %></div>
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();"></ul>
<table id="rulelst" class="x_table">
<tr class="x_td2 odd">
<td style="width: 50%;"><% multilang(LANG_ETHERNET_WAN_CONNECTION); %></td>
<td style="width: 50%;"><% multilang(LANG_MLD_PROXY_ENABLE); %></td>
</tr>
</table>
	

<div id="div_save_proxy" class="x_form_save">
	<input type="hidden" name="submit-url" value="/mld.asp">
	<input type="submit" id="btn_save_proxy" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>"  />				
	<input type="hidden" name="checkedIdx" value="65535">
	<input type="button" id="btn_cancel_proxy" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" onClick="reFresh()" />
</div>
</div>
</form>

</div>

<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>



