
<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript">

var wan_list = [];
<% initProductInfo(); %>

/*
ddns_enable="0";
ddns_server="";
name_server="";
service_port="0";
ddns_domain="";
ddns_user_name="";
ddns_password="";
*/

</script>

<script type="text/javascript">

Ont.CurMainMenu = "application";
Ont.CurSubMenu = "ddns";

function SetServer()
{
	if($("#provider").val()=="gnudip")
	{
		$("#div_name_server").show();
	}
	else
	{
		$("#div_name_server").hide();
	}
}

function CheckValue(var_name)
{
	var element = $("#" + var_name);
	if(true == $("#ddnsEnable").prop("checked"))
	{
		if(element.val()=="")
		{
			alert("<% multilang(LANG_INVALID_VALUE); %>");
			element.focus();
			element.select();
			return false;
		}
		return true;
	}
	return true;
}

function ddns_web_submit()
{

	if(!CheckValue("provider")) return false;
	if($("#provider").val()=="gnudip")
	{
		if(!is_domain($("#nameserver").val()))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_SERVER_ADDRESS); %>");
			return false;
		}
		if(!IsPort($("#serviceport").val()))
		{
			alert("<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>");
			return false;
		}
	}
	if(!is_domain($("#hostname").val()))
	{
		alert("<% multilang(LANG_INVALID_URL); %>");
		return false;
	}
	if(!CheckValue("ddnsusername")) return false;
	if(!CheckValue("ddnspassword")) return false;

	$("#XForm").submit();
}

function WebInit()
{
/*	
	$("#provider").change(function(){
		SetServer();
	});	
	$("#ddns_wan").change(function(){	
		var id = parseInt($("#ddns_wan").selectedIndex);	
		WanChange(id);	
	});
*/	
	$("#btn_save").click(function(){
		//ddns_web_submit();
		btnApply();
	});
	$("#btn_cancel").click(function(){
		reFresh();
	});
	
/*	$("#provider").val(ddns_server);
	SetServer();
	if($("#provider").val()=="gnudip")
	{
		$("#nameserver").val(name_server);
		$("#serviceport").val(service_port);
	}
	$("#hostname").val(ddns_domain);
	$("#orayusername").val(ddns_user_name);
	$("#oraypassword").val(ddns_password);
	$("#ddnsEnable").attr("checked", (ddns_enable == "1")?true:false);
*/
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
	on_init();
	ddnsChange();
	initMainContent();

	$S("XWebPageName", Ont.CurSubMenu);
	//$("#XForm").attr("action", "/boaform/admin/" + Ont.CurSubMenu + "_Form");
	$("#XForm").attr("action", "/boaform/admin/" +"formDDNS");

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

function checkChange(cb)
{
	if(cb.checked==true){
		cb.value = 1;
	}
	else{
		cb.value = 0;
	}
}

var cgi = new Object();
var rules = new Array();
var links = new Array();
with(links){<% listWanif("rt"); %>}
with(rules){<% showDNSTable(); %>}

function on_chkclick(index)
{
	if(index < 0 || index >= rules.length)
		return;
	rules[index].select = !rules[index].select;
}

/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	with ( document.forms[0] )
	{
		for(var i = 0; i < links.length; i++)
		{
			ifname.options.add(new Option(links[i].name, links[i].ifIndex));
		}
	}

	ddnsChange();
	
	sji_docinit(document, cgi);

	if(rulelst.rows)
	{
		while(rulelst.rows.length > 1){rulelst.deleteRow(1);}
	}
	for(var i = 0; i < rules.length; i++)
	{
		var row = rulelst.insertRow(i + 1);

		row.nowrap = true;
		row.vAlign = "top";

		var cell = row.insertCell(0);
		cell.innerHTML = rules[i].hostname;
		cell = row.insertCell(1);
		cell.innerHTML = rules[i].username;
		cell = row.insertCell(2);
		cell.innerHTML = rules[i].provider;
		cell = row.insertCell(3);
		cell.innerHTML = rules[i].ifname;
		cell = row.insertCell(4);
		cell.innerHTML = rules[i].Enabled;	
		cell = row.insertCell(5);
		cell.innerHTML = "<input type=\"checkbox\" onClick=\"on_chkclick(" + i + ");\">";
	}
	if(rules.length == 0)
	{
		XForm.remove.disabled = true;
	}
	if(cgi.ddnsEnable == false)
	{
		document.getElementById("ddnsConfig").style.display = "none";
		return true;
	}
}

function on_action(act)
{
	XForm.action.value = act;

	if (act == "sw" && !XForm.ddnsEnable.checked) {
		if (!confirm("<% multilang(LANG_CONFIRM_STOP_DDNS); %>")) {
			XForm.ddnsEnable.checked = true;
			return;
		}
	}

	if (act == "rm" && rules.length > 0) {
		XForm.bcdata.value = sji_encode(rules, "select");
	}

	with(XForm) {
		//submit();
		$("#XForm").submit();
	}
}

function ddnsChange()
{
	with(XForm)
	{
		switch(provider.value)
		{
			case "oray":
			document.getElementById("orayInfo").style.display = "block";
			document.getElementById("dyndnsInfo").style.display = "none";
			document.getElementById("gnudipInfo").style.display = "none";
			document.getElementById("tzoInfo").style.display = "none";
			document.getElementById("odsInfo").style.display = "none";
			break;
			case "dyndns":
			document.getElementById("orayInfo").style.display = "none";
			document.getElementById("dyndnsInfo").style.display = "block";
			document.getElementById("gnudipInfo").style.display = "none";
			document.getElementById("tzoInfo").style.display = "none";
			document.getElementById("odsInfo").style.display = "none";
			break;
			case "gnudip":
			document.getElementById("orayInfo").style.display = "none";
			document.getElementById("dyndnsInfo").style.display = "none";
			document.getElementById("gnudipInfo").style.display = "block";
			document.getElementById("tzoInfo").style.display = "none";
			document.getElementById("odsInfo").style.display = "none";
			break;
			case "tzo":
			document.getElementById("orayInfo").style.display = "none";
			document.getElementById("dyndnsInfo").style.display = "none";
			document.getElementById("gnudipInfo").style.display = "none";
			document.getElementById("tzoInfo").style.display = "block";
			document.getElementById("odsInfo").style.display = "none";
			break;
			case "ods":
			document.getElementById("orayInfo").style.display = "none";
			document.getElementById("dyndnsInfo").style.display = "none";
			document.getElementById("gnudipInfo").style.display = "none";
			document.getElementById("tzoInfo").style.display = "none";
			document.getElementById("odsInfo").style.display = "block";
			break;
		}
	}
}

function btnApply()
{
	if(!sji_checkhostname(XForm.hostname.value, 1, 32))
	{
		alert("<% multilang(LANG_INVALID_HOST_NAME); %>");
		return false;
	}

	var ddns = XForm.provider.value;

	if(ddns == "oray")
	{
		if(!sji_checkusername(XForm.orayusername.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_USERNAME); %>");
			return false;
		}
		if(!sji_checkpswnor(XForm.oraypassword.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_PASSWORD); %>");
			return false;
		}
	}
	else if(ddns == "dyndns")
	{
		if(!sji_checkusername(XForm.dynusername.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_USERNAME); %>");
			return false;
		}
		if(!sji_checkpswnor(XForm.dynpassword.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_PASSWORD); %>");
			return false;
		}
	}
	else if(ddns == "gnudip")
	{
		if(!sji_checkusername(XForm.gnudipusername.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_USERNAME); %>");
			return false;
		}
		if(!sji_checkpswnor(XForm.gnudippassword.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_PASSWORD); %>");
			return false;
		}
	}
	else if(ddns == "tzo")
	{
		if(!sji_checkusername(XForm.tzousername.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_USERNAME); %>");
			return false;
		}
		if(!sji_checkpswnor(XForm.tzopassword.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_PASSWORD); %>");
			return false;
		}
	}
	else if(ddns == "ods")
	{
		if(!sji_checkusername(XForm.odsusername.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_USERNAME); %>");
			return false;
		}
		if(!sji_checkpswnor(XForm.odspassword.value, 0, 32))
		{
			alert("<% multilang(LANG_INVALID_VALUE_IN_PASSWORD); %>");
			return false;
		}
	}
	console.log("11111");
	//form.submit();
	$("#XForm").submit();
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
<form id="XForm" name="XForm" method="post" action="" >
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_MENU_APPLICATION_DDNS); %>", "ddns_cfg");</script>
<div id="x_ddns_cfg" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_MENU_APPLICATION_DDNS); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %>：</li>
		<li class="x_form_input"><input id="ddnsEnable" name="ddnsEnable" type="checkbox" onClick="on_action('sw')" /></li> 
	</ul>

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SERVICE_PROVIDER); %>：</li>
	    <li class="x_form_input">
	    <select name="provider" id="ddnsserver" onChange="ddnsChange()">
          <option value="dyndns" selected="selected">Dyndns.org</option>
		  <option value="oray">ORAY</option>
          <option value="gnudip">gnudip</option>
      <!--    <option value="tzo">tzo</option>
          <option value="ods">ods</option>    -->
        </select>
	  </li>
	</ul>
	
<div id="div_name_server" style="text-align: left; display:none;">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
	<li class="x_form_caption"><% multilang(LANG_SERVER_IP_ADDR); %></li>
	<li class="x_form_input"><input name="nameserver" id="nameserver" type="text" value="" maxlength="32" onkeypress="return OnKeyPress(event, X_INPUT_URL);" /></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
	<li class="x_form_caption"><% multilang(LANG_SERVER_PORT); %></li>
	<li class="x_form_input"><input name="serviceport" id="serviceport" type="text" value="" maxlength="32" onkeypress="return OnKeyPress(event, X_INPUT_URL);" /></li>
	</ul>
</div>

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_DOMAIN_NAME); %>：</li>
		<li class="x_form_input"><input name="hostname" id="hostname" type="text" value="" maxlength="32" onkeypress="return OnKeyPress(event, X_INPUT_URL);" /></li>
	</ul>

	<ul class="x_form_line" onmouseover="$H('接口.');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_INTERFACE); %>：</li>
	    <li class="x_form_input">
	    <select name="ifname" id="ifname">
          <option value="LAN">LAN/br0</option>	  
        </select>
	  </li>
	</ul>
	
<div id="dyndnsInfo">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_USERNAME); %>：</li>
		<li class="x_form_input"><input name="dynusername" id="dynusername" type="text" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_ID);" /></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PASSWORD); %>：</li>
		<li class="x_form_input"><input name="dynpassword" id="dynpassword" type="password"  maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" /></li>
	</ul>
</div>

<div id="orayInfo">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_USERNAME); %>：</li>
		<li class="x_form_input"><input name="orayusername" id="orayusername" type="text" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_ID);"/></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PASSWORD); %>：</li>
		<li class="x_form_input"><input name="oraypassword" id="oraypassword" type="password"  maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);"/></li>
	</ul>
</div>

<div id="gnudipInfo">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_USERNAME); %>：</li>
		<li class="x_form_input"><input name="gnudipusername" id="gnudipusername" type="text" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_ID);"/></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PASSWORD); %>：</li>
		<li class="x_form_input"><input name="gnudippassword" id="gnudippassword" type="password"  maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" /></li>
	</ul>
</div>

<div id="tzoInfo" style="display:none;">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_USERNAME); %>：</li>
		<li class="x_form_input"><input name="tzousername" id="tzousername" type="text" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_ID);"/></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PASSWORD); %>：</li>
		<li class="x_form_input"><input name="tzopassword" id="tzopassword" type="password"  maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" /></li>
	</ul>
</div>

<div id="odsInfo" style="display:none;">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_USERNAME); %>：</li>
		<li class="x_form_input"><input name="odsusername" id="odsusername" type="text" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_ID);"/></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PASSWORD); %>：</li>
		<li class="x_form_input"><input name="odspassword" id="odspassword" type="password"  maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" /></li>
	</ul>
</div>

</div>
</div>

<div id="ddnsConfig">
<table id="rulelst" class="x_table">
<tbody>
<tr>
<th style="width: 15%;"><% multilang(LANG_SERVER_NAME); %></th>
<th style="width: 15%;"><% multilang(LANG_USERNAME); %></th>
<th style="width: 15%;"><% multilang(LANG_SERVICE_PROVIDER); %></th>
<th style="width: 15%;"><% multilang(LANG_INTERFACE); %></th>
<th style="width: 15%;"><% multilang(LANG_ENABLE); %></th>
<th style="width: 15%;"><% multilang(LANG_DELETE); %></th>
</tr>
</tbody>
</table>
</div>

<div class="x_form_save">
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_ADD); %>" />
	<input type="button"  id="remove" name="remove" class="btn_cancel" onClick="on_action('rm')" value="<% multilang(LANG_DELETE); %>"/>
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" /> 

	<input type="hidden" id="action" name="action" value="ad">
	<input type="hidden" id="bcdata" name="bcdata" value="le">
	<input type="hidden" value="/ddns.asp" name="submit-url">
</div>

</form>

<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>



