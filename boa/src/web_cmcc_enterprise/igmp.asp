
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
var cgi = new Object();
with(rules){<% igmproxyList(); %>}

</script>

<script type="text/javascript">

Ont.CurMainMenu = "application";
Ont.CurSubMenu  = "igmp";

function on_chkclick(index)
{
	if(index < 0 || index >= rules.length)
		return; 
	rules[index].dirty = true;
}


function WebInit()
{	
	sji_docinit(document);

	$("#snooping").attr("checked", (igmp.snoopingEnable == "1")?true:false);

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
		
		rules[i].dirty = false;
		
		var cell = row.insertCell(0);
		cell.innerHTML = rules[i].ifName;
		cell = row.insertCell(1);
		if(rules[i].enable)
			cell.innerHTML = "<input type=\"checkbox\" onClick=\"on_chkclick(" + i + ");\" checked>";
		else
			cell.innerHTML = "<input type=\"checkbox\" onClick=\"on_chkclick(" + i + ");\">";
	}
	RecalcHelpHeight();

}

function on_submit() 
{
	with ( document.forms[1] ) 
	{
	   for(var i = 0; i < rules.length; i++){
	   var row=rulelst.rows[i+1];
	   var cell = row.cells[1];
	   
	    if(cell.children[0].checked==true)
	   	 rules[i].enable =1;
	     else 
	   	rules[i].enable =0;
	   
	      
       } 
		document.forms[1].bcdata.value = sji_encode(rules, "dirty");
		submit();
	}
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
	//$("#XForm").attr("action", "/boaform/" + Ont.CurSubMenu + "_Form");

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



<script type="text/javascript">WriteMainTitle("IGMP SNOOPING", "igmp_snooping");</script>
<div id="x_igmp_snooping" class="x_main_content">
<form id="snoopForm" action="/boaform/igmp_Form" method=POST name="igmpsnoop">
<div class="x_sub_title">IGMP SNOOPING <% multilang(LANG_CONFIGURATION); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %> IGMP SNOOPING：</li>
		<li class="x_form_input">
			<input id="snooping" name="snooping" type="checkbox"/> 
		</li>
	</ul>
</div>
<div id="div_save" class="x_form_save">
	<input type="hidden" name="submit-url" value="/igmp.asp">
	<input type="submit" id="btn_save_snoop" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel_snoop" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" onClick="reFresh()" />
</div>
</form>
</div>


<script type="text/javascript">WriteMainTitle("IGMP PROXY", "igmp_proxy");</script>
<div id="x_igmp_proxy" class="x_main_content">
<form id="proxyForm" action="/boaform/formIgmproxy" method=POST name="igmpsnoop">

<div class="x_sub_title"><% multilang(LANG_IGMP_PROXY_SETTING); %></div>
<div class="x_form_area">
<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();"></ul>
<table id="rulelst" class="x_table">
<tr class="x_td2 odd">
<td style="width: 50%;"><% multilang(LANG_ETHERNET_WAN_CONNECTION); %></td>
<td style="width: 50%;"><% multilang(LANG_IGMP_PROXY_ENABLE); %></td>
</tr>
</table>
</div>
<div id="div_save_proxy" class="x_form_save">
	<input type="hidden" name="submit-url" value="/igmp.asp">
	<input type="submit" id="btn_save_proxy" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" onClick="on_submit()" />				
	<input type="hidden" name="bcdata" value="le">
	<input type="button" id="btn_cancel_proxy" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" onClick="reFresh()" />
</div>
</form>
</div>

<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>



