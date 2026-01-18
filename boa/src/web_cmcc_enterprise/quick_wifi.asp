<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">
</style>

<script type="text/javascript">

<% initProductInfo(); %>

var WifiConfig = {};
var WifiSsidCfg = [{}, {}, {}, {}];
var WifiRadiusIf = [];
var WifiSsidConfig = [{}, {}, {}, {}];

<% listWlanStatus(); %>
</script>

<script type="text/javascript">
//<![CDATA[

Ont.CurMainMenu = "quickset";
Ont.CurSubMenu  = "quick_wifi";

function WebInit()
{
	wifi_web_init();
		
	$("#security_method").change(function() {
		doSecSel();
	});
		
	$("#btn_save").click(function() {
		wifi_web_submit();
	});
	
	$("#pwstate").click(function() {
		pwstate_change();
	});
}

function pwstate_change()
{
	if (true != $("#pwstate").is(":checked"))
	{
		$("#wep_key0")[0].type = "password";
		$("#wep_key1")[0].type = "password";
		$("#wep_key2")[0].type = "password";
		$("#wep_key3")[0].type = "password";	
		$("#pskValue")[0].type = "password";
		$("#ent_key")[0].type = "password";
	}
	else
	{
		$("#wep_key0")[0].type = "text";
		$("#wep_key1")[0].type = "text";
		$("#wep_key2")[0].type = "text";
		$("#wep_key3")[0].type = "text";	
		$("#pskValue")[0].type = "text";
		$("#ent_key")[0].type = "text";
	}
}

function doSecSel()
{
	var index = $("#security_method").get(0).selectedIndex;
	if (index == 0)
	{
		$("#div_wep").hide();
		$("#div_per").hide();
		$("#div_ent").hide();
	}
	else if (index == 1)
	{
		$("#div_per").hide();
		$("#div_ent").hide();
		$("#div_wep").show();
	}
	else
	{
		$("#div_per").show();
		$("#div_ent").hide();
		$("#div_wep").hide();
	}

	RecalcHelpHeight();

}

function isSsidNameUnsafe(compareChar)
{
	var unsafeString = "\\\"\'";

	if (unsafeString.indexOf(compareChar) == -1)
	{
		return false; // found no unsafe chars, return false
	}
	else
	{
		return true;
	}
}

function isValidSsidName(ssidname)
{
	var i = 0;
	
	for (i = 0; i < ssidname.length; i++)
	{
		if (isSsidNameUnsafe(ssidname.charAt(i)) == true)
			return false;
	}
	return true; 
}

function doCheckValue()
{
	if ($("#ssid_name").val().length == 0)
	{
		alert("ssid name should not be NULL");
		$("#ssid_name").focus();
		return false ;
	}
	if (false == isValidSsidName($("#ssid_name").val()))
	{
		alert("ssid name have invalid character");
		$("#ssid_name").focus();
		return false ;
	}
	var ssid_index = 0;
	
	var index = $("#security_method").get(0).selectedIndex;
	if (index == 0)
		return true;
	else if (index == 1)
	{		
		var wepkeylen = WifiSsidCfg[ssid_index].wepKeyLen;		
		var keyIndex = $("#defaultKeyidx").val();
		if ((keyIndex < 0) || (keyIndex > 3))
		{
		    alert("<% multilang(LANG_WEP_KEY_INDEX_ERROR);%>");
			return false;
		}
		if (wepkeylen == "0")  //40 bit
		{
			if ( ($("#wep_key"+keyIndex).val() == "") 
				|| (($("#wep_key"+keyIndex).val().length != 10) && ($("#wep_key" + keyIndex).val().length != 5)))
			{
				alert("<% multilang(LANG_PASSWORD);%> " + keyIndex + " <% multilang(LANG_10_HEX_OR_5_CHAR);%>");
				$("#wep_key" + keyIndex).focus();
				return false;
			}
			else
			{
				if ($("#wep_key" + keyIndex).val().length == 10)
				{
					if (!isValidHexKey($("#wep_key" + keyIndex).val(), 10))
					{
						alert("<% multilang(LANG_PASSWORD);%> " + keyIndex + " <% multilang(LANG_INCLUDE_ILLEGAL_HEX);%>");
						$("#wep_key" + keyIndex).focus();
						return false;
					}
				}
			}
		}
		else if (wepkeylen == "1")  //104 bit
		{
			if (($("#wep_key" + keyIndex).val() == "") 
				|| ($("#wep_key" + keyIndex).val().length != 13) && ($("#wep_key" + keyIndex).val().length != 26))
			{
				alert("<% multilang(LANG_PASSWORD);%> " + keyIndex + " <% multilang(LANG_DIAG_ON_MANUAL);%>");
				$("#wep_key" + keyIndex).focus();
				return false;
			}
			else
			{
				if ($("#wep_key" + keyIndex).val().length == 26)
				{
					if (!isValidHexKey($("#wep_key" + keyIndex).val(), 26))
					{
						alert("<% multilang(LANG_PASSWORD);%> " + keyIndex + " <% multilang(LANG_INCLUDE_ILLEGAL_HEX);%>");
						$("#wep_key" + keyIndex).focus();
						return false;
					}
				}
			}
		}
		
	}
	else
	{
		if ($("#pskValue").val().length < 8 || $("#pskValue").val().length > 64)
		{
			alert("<% multilang(LANG_PASSWORD_LENGTH_SHOULD);%>8-64");
			$("#pskValue").focus();
			return false;
		}
		else if ($("#pskValue").val().length == 64)
		{
			if (!isValidHexKey($("#pskValue").val(), 64))
			{
				alert("<% multilang(LANG_PASSWORD);%><% multilang(LANG_INCLUDE_ILLEGAL_HEX);%>");
				$("#pskValue").focus();
				return false;
			}
		}
	}	
}

function wifi_web_submit()
{

	$("#ssid_name").val($("#ssid_name_sub").val());
	if (false == doCheckValue())
		return;
	$("#XForm").submit();
}

function wifi_web_init()
{
	$("#pwstate").attr("checked", false);
	$("#wlanEnabled").attr("checked", (WifiConfig.enable == 1) ? true : false);
	doSsidSel();
	pwstate_change();
}

function doSsidSel()
{
	var ssid_index = 0;
	
    $("#ssid_name").val(WifiSsidCfg[ssid_index].ssid_name);
	$("#ct_ssid").val(WifiSsidCfg[ssid_index].prefix);
	$("#ct_ssid").readOnly = true;
	$("#ct_ssid").attr("disabled", true);
	$("#ssid_name_sub").val(WifiSsidCfg[ssid_index].ssid_name);
	$("#security_method").get(0).selectedIndex = WifiSsidCfg[ssid_index].security_mode;
	$("#defaultKeyidx").get(0).selectedIndex = WifiSsidCfg[ssid_index].wepKeyIndex;
	$("#wep_key0").val(WifiSsidCfg[ssid_index].wepKey[0]);
	$("#wep_key1").val(WifiSsidCfg[ssid_index].wepKey[1]);
	$("#wep_key2").val(WifiSsidCfg[ssid_index].wepKey[2]);
	$("#wep_key3").val(WifiSsidCfg[ssid_index].wepKey[3]);	
	$("#pskValue").val(WifiSsidCfg[ssid_index].perKey);
	$("#ent_key").val(WifiSsidCfg[ssid_index].entKey);
	
	if (WifiSsidCfg[ssid_index].security_mode == 0)
	{
		$("#div_wep").hide();
		$("#div_per").hide();
		$("#div_ent").hide();
	}
	else if (WifiSsidCfg[ssid_index].security_mode == 1)
	{
		$("#div_wep").show();
		$("#div_per").hide();
		$("#div_ent").hide();
	}
	else
	{
		$("#div_wep").hide();
		$("#div_per").show();
		$("#div_ent").hide();
		$("#pskValue").val(WifiSsidCfg[ssid_index].perKey);
	}
		
	RecalcHelpHeight();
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
	$("#XForm").attr("action", "/boaform/admin/formEntWlanSetup");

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
	var webdevicename=Ont.Webdevicename + "<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY);%>";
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
		<div id="dev_info"><% multilang(LANG_TERM_MODEL);%>：<span id="device_name"></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME);%>，<span id="login_username">admin</span>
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
<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<!--<script type="text/javascript">WriteMainTitle("无线配置", "wlan_cfg");</script>-->
<div id="x_wlan_cfg" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_MENU_QUICK_WIFI);%></div>
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENABLE);%>/<% multilang(LANG_CLOSE);%>');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_WIRELESS);%>：</li>
		<li class="x_form_input"><input type="checkbox" id="wlanEnabled" name="wlanEnabled" value="ON" /></li>
	</ul>
	
	<ul class="x_form_line" onmouseover="$H('SSID <% multilang(LANG_NAME);%> .');" onmouseout="$H();">
		<li class="x_form_caption">SSID<% multilang(LANG_NAME);%>：</li>
		<li class="x_form_input">
			<input type="text" id="ct_ssid" style="width:100px" />
			<input type="text" id="ssid_name_sub" style="width:120px" maxlength="32" onkeypress="return OnKeyPress(event, X_INPUT_SSID);" />
			<input type="hidden" id="ssid_name" name="ssid_name" />
		</li>
	</ul>
	
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENCRYPT_MODE);%>.');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_WIRELESS);%><% multilang(LANG_OMCI_OLT_MODE);%>：</li>
		<li class="x_form_input"><select id="security_method" name="security_method">
		<option value="0" selected="selected">OPEN</option>
		<option value="1">WEP</option>
		<option value="2">WPA</option>
		<option value="3">WPA2</option>
		<option value="4">WPA-PSK/WPA2-PSK</option>
		</select>
		</li>
	</ul>
	
	<div id="div_wep">
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_DEFAULT);%> wep <% multilang(LANG_ENCRYPT_KEY_INDEX);%>.');" onmouseout="$H();">
		<li class="x_form_caption">WEP Key Index：</li>
		<li class="x_form_input"><select id="defaultKeyidx" name="defaultKeyidx" style="width:60px">
		<option value="0" selected="selected">1</option>
		<option value="1">2</option>
		<option value="2">3</option>
		<option value="3">4</option>
		</select></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_PASSWORD);%>1.');" onmouseout="$H();">
		<li class="x_form_caption">WEP<% multilang(LANG_PASSWORD);%>1：</li>
		<li class="x_form_input"><input type="text" id="wep_key0" name="wep_key0" style="width:200px" maxlength="26" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);"/></li>
	</ul>

	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_PASSWORD);%>2.');" onmouseout="$H();">
		<li class="x_form_caption">WEP<% multilang(LANG_PASSWORD);%>2：</li>
		<li class="x_form_input"><input type="text" id="wep_key1" name="wep_key1" style="width:200px" maxlength="26" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);"/></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_PASSWORD);%>3.');" onmouseout="$H();">
		<li class="x_form_caption">WEP<% multilang(LANG_PASSWORD);%>3：</li>
		<li class="x_form_input"><input type="text" id="wep_key2" name="wep_key2" style="width:200px" maxlength="26" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);"/></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_PASSWORD);%>4.');" onmouseout="$H();">
		<li class="x_form_caption">WEP<% multilang(LANG_PASSWORD);%>4：</li>
		<li class="x_form_input"><input type="text" id="wep_key3" name="wep_key3" style="width:200px" maxlength="26" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);"/></li>
	</ul>
	</div>

	<div id="div_per">
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_PASSWORD);%>.');" onmouseout="$H();">
        <li class="x_form_caption"><% multilang(LANG_WIRELESS_ENCRYPT_KEY);%>：</li>
        <li class="x_form_input"><input type="text" id="pskValue" name="pskValue" style="width:200px" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" /></li>
	</ul>
	</div>

	<div id="div_ent">
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_PASSWORD);%>.');" onmouseout="$H();">
		<li class="x_form_caption">WPA<% multilang(LANG_PASSWORD);%>：</li>
		<li class="x_form_input"><input type="text" id="ent_key" name="ent_key" style="width:200px" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" /></li>
	</ul>
	</div>
	
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_DISPLAY);%>.');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_DISPLAY);%><% multilang(LANG_PASSWORD);%>:</li>
		<li class="x_form_input"><input type="checkbox" id="pwstate" name="pwstate" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" /></li>
	</ul>
</div>
</div>


<div id="div_save" class="x_form_save">
	<input type="hidden" name="enableSSID" value="1">
	<input type="hidden" name="auth_type" value="2">
	<input type="hidden" name="length0" value="0">
	<input type="hidden" name="wpaSSID" value="0">
	<input type="hidden" name="ssid_idx" value="0">
	<input type="hidden" name="wpaAuth" value="psk">
	<input type="hidden" name="ciphersuite" value="2">
	<input type="hidden" value="/quick_wifi.asp" name="submit-url">
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_CONFIRM);%>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL);%>" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


