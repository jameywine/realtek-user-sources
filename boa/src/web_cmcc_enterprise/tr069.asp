
<% cmccEnterpriseHtmlCommonHead(); %>
<link rel="stylesheet" type="text/css" href="/style/tr069.css">

<script type="text/javascript">

<% initProductInfo(); %>

var over;
var loid;
var password;
var registered = 0;
var btn_disabled = 0;
<% initE8clientUserRegPage(); %>
var Tr069Config = {};
var LoidConfig = {};
var UserInfoCfg = {};

Tr069Config.AcsURL = "<% getInfo("acs-url"); %>";
Tr069Config.AcsUser = "<% getInfo("acs-username"); %>";
Tr069Config.AcsPwd = "<% getInfo("acs-password"); %>";
Tr069Config.conreqpath = "<% getInfo("conreq-path"); %>";
Tr069Config.ConnReqUser = "<% getInfo("conreq-name"); %>";
Tr069Config.ConnReqPwd = "<% getInfo("conreq-pw"); %>";
Tr069Config.Inform = "<% checkWrite("tr069-inform-1"); %>";
Tr069Config.InformInterval = "<% getInfo("inform-interval"); %>";
Tr069Config.showSoap = "<% getInfo("showSoap"); %>"
Tr069Config.DisConReq = "<% getInfo("DisConReq"); %>"
Tr069Config.OltAuth = "";
Tr069Config.Tr069Enable = "1";
Tr069Config.MdwUrl = "";
Tr069Config.SslEnable = "0";
Tr069Config.Sslcrtstatus = "0";
Tr069Config.Sslpemstatus = "0";


LoidConfig.loid = "";
LoidConfig.password = "";
LoidConfig.preserv_previous_loid = "";


UserInfoCfg.loid = "";
UserInfoCfg.password = "aDm8H%MdA";


</script>

<script type="text/javascript">
//<![CDATA[

Ont.CurMainMenu = "admin";
Ont.CurSubMenu = "tr069";
var tr069Configurable = <% getInfo("cwmp_conf"); %>;
var _certStatus = <% getInfo("ca-status"); %>;
var _certStatus1 = <% getInfo("cert-status"); %>;
var msg = new Array(6);
msg[0] = "<% multilang(LANG_TR069_UPLOAD_CERTIFICATE_SUCCESS); %>";   
msg[1] = "<% multilang(LANG_TR069_CERTIFICATE_INVALID); %>";   
msg[2] = "<% multilang(LANG_TR069_CERTIFICATE_DISABLE); %>"; 
msg[3] = "<% multilang(LANG_TR069_CERTIFICATE_ENABLE); %>"; 
msg[4] = "<% multilang(LANG_TR069_CERTIFICATE_NOT_EXIST); %>";  
msg[5] = "<% multilang(LANG_TR069_CERTIFICATE_TOO_BIG); %>";

var msg_2 = "(<% multilang(LANG_TR069_ONU_NO_CERTIFICATE); %>)";

function WebInit()
{
	tr069_web_init();
	on_init_auth();
	
	
}
/*
 * isCharUnsafe - test a character whether is unsafe
 * @c: character to test
 */
function isInvalidChar(c)
{
	var unsafeString = "\"\\`\,='\t";

	return unsafeString.indexOf(c) != -1 
		|| c.charCodeAt(0) <= 32 
		|| c.charCodeAt(0) >= 123;
}

/*
 * isIncludeInvalidChar - test a string whether includes invalid characters
 * @s: string to test
 */
function isInvalidInput(s) 
{
	var i;	

	for (i = 0; i < s.length; i++) {
		if (isInvalidChar(s.charAt(i)) == true)
			return true;
	}

	return false;
} 
function sji_checkhttpurl(url)
{
	if(typeof url == "undefined")return false;
	var pattern = /^(https?:\/\/)?((((\d+.){3}\d+)|([a-zA-Z]\w*(.\w+){2,}))(:[0-9]+)?(\/\S*)*)$/;

	return pattern.test(url);
}
function sji_checknum(str)
{
	if(typeof str == "undefined")return false;
	var pattern = /^[0-9]{1,}$/;
	return pattern.test(str);
}

function tr069_web_submit(act)
{
	with ( document.forms[0] ) 
	{
		action.value = act;
		if(act=="sv")
		{
			if (acsURL.value.length > 256) 
			{
				alert('<% multilang(LANG_ERROR_TR069_ACS_URL_TOO_LONG); %> [1-256].');
				acsURL.focus();
				return false;
			}
			if(!sji_checkhttpurl(acsURL.value))
			{
				if(!acsURL.value=="")
				{
					alert("<% multilang(LANG_STRACSURLWRONG); %>");
					acsURL.focus();
					return false;
				}
			}
			if(!sji_checknum(informInterval.value))
			{
				alert("<% multilang(LANG_ERROR_TR069_INFORM_PERIOD_INVALID); %>");
				informInterval.focus();
				return false;
			}
			if (acsUser.value.length > 256) 
			{
				alert('<% multilang(LANG_STRUSERNAMETOOLONG); %> [0-256].');
				acsUser.focus();
				return false;
			}
			if(isInvalidInput(acsUser.value))
			{
				alert("<% multilang(LANG_INVALID_USER_NAME); %>");
				acsUser.focus();
				return false;
			}      
			if (acsPwd.value.length > 256) 
			{
				alert('<% multilang(LANG_STRPASSTOOLONG); %> [0-256].');
				acsPwd.focus();
				return false;
			}
			if(isInvalidInput(acsPwd.value))
			{
				alert("<% multilang(LANG_INVALID_PASSWORD); %>");
				acsPwd.focus();
				return false;
			}      
			if (connReqUser.value.length > 256) 
			{
				alert('<% multilang(LANG_STRUSERNAMETOOLONG); %> [0-256].');
				connReqUser.focus();
				return false;
			}
			if(isInvalidInput(connReqUser.value))
			{
				alert("<% multilang(LANG_INVALID_USER_NAME); %>");
				connReqUser.focus();
				return false;
			}
			if (connReqPwd.value.length > 256) 
			{
				alert('<% multilang(LANG_STRPASSTOOLONG); %> [0-256].');
				connReqPwd.focus();
				return false;
			}
			if(isInvalidInput(connReqPwd.value))
			{
				alert("<% multilang(LANG_INVALID_PASSWORD); %>");
				connReqPwd.focus();
				return false;
			}
			ShowSoap.value = showSoap.checked?1:0;
			DisConReq.value = disConReq.checked?0:1;
			inform.value = Inform.checked?1:0;
			applyTr069Config.value = "applyTr069Config";
			document.forms["form_69config"].submit();
			return true;
		}
	}

	return false;
}

function submit_CAcert()
{
	with ( document.forms[1] ) 
	{
		if (binary.value == "") 
		{
			alert("<% multilang(LANG_TR069_PLEASE_SELECT_CERTIFICATE); %>");
			return false;
		}
		else
			document.forms["ca_cert"].submit();
		
		return true;
	}
}
function submit_CPEcert()
{
	with ( document.forms[2] ) 
	{
		if (binary1.value == "") 
		{
			alert("<% multilang(LANG_TR069_PLEASE_SELECT_CERTIFICATE); %>");
			return false;
		}
		else
			document.forms["cpe_cert"].submit();
		
		return true;
	}
}
function update_cert_info()
{	
	document.write('<ul class=\"x_form_line\" onmouseover=\"$H(\'\');\" onmouseout=\"$H();\">');
	document.write('<li class=\"x_form_caption\"><% multilang(LANG_TR069_CERTIFICATE_STATUS); %>：</li>');
	
	for (var i=0; i<2; i++)
	{
		if (form_69config.certauth[i].checked)
		{
			var vcert = form_69config.certauth[i].value;
			break;
		}
	}		
	//This time sample board show msg anyway
	if (vcert!=0)
	{		

		if ((_certStatus >= 0) && (_certStatus <= 5))
		{		
			document.write( '<li class=\"x_form_caption\">' + msg[_certStatus] + '</li>');
		}

	}
	else
	{
		document.write( '<li class=\"x_form_caption\">' + msg_2 + '</li>');
	}
	document.write('</ul>');
}

function update_cert_info1()
{	
	document.write('<ul class=\"x_form_line\" onmouseover=\"$H(\'\');\" onmouseout=\"$H();\">');
	document.write('<li class=\"x_form_caption\"><% multilang(LANG_TR069_CERTIFICATE_STATUS); %>：</li>');
	
	for (var i=0; i<2; i++)
	{
		if (form_69config.certauth[i].checked)
		{
			var vcert = form_69config.certauth[i].value;
			break;
		}
	}		
	//This time sample board show msg anyway
	if (vcert!=0)
	{		

		if ((_certStatus1 >= 0) && (_certStatus1 <= 5))
		{		
			document.write( '<li class=\"x_form_caption\">' + msg[_certStatus1] + '</li>');
		}

	}
	else
	{
		document.write( '<li class=\"x_form_caption\">' + msg_2 + '</li>');
	}
	document.write('</ul>');
}
function on_init_auth()
{
	if (over == 1) {
		document.getElementById("normaldisplay").style.display = "none";
		document.getElementById("errordisplay").style.display = "block";
		document.getElementById("over_msg").style.display = "block";
	} else {
		document.getElementById("normaldisplay").style.display = "block";
		document.getElementById("errordisplay").style.display = "none";
		document.getElementById("loid").value = loid;
		document.getElementById("password").value = password;
	}


	if(btn_disabled)
	{
		document.getElementById("loid").disabled = true;
		document.getElementById("password").disabled = true;
		document.getElementById("regbutton").disabled = true;
		document.getElementById("reset_btn").disabled = true;
}
}

function reset_loid()
{
	document.getElementById("loid").value = loid;
	document.getElementById("password").value = password;
}
function on_submit_auth() 
{
//	var loid = document.getElementById("loid");
	var newpassword = document.getElementById("password").value;
	if(newpassword == password)
	{
		alert("<% multilang(LANG_PASSWORD_SHOULD_BE_NOT_THE_SAME); %>");
		return false;
	}
	var regbutton = document.getElementById("regbutton");


	regbutton.disabled = true;

	return true;
}

function tr069_web_init()
{
	$("#li_loid").html("<% multilang(LANG_LOID); %>:");
	$("#li_psw").html("<% multilang(LANG_LOID_PASSWORD); %>:");
	$("#li_pass").html("<% multilang(LANG_PLOAM_PASSWORD); %>:");
	
	if(Ont.DisableLoidCfg == 0)
	{
		$("#olt_loid").show();
		$("#olt_loid_psw").show();
		$("#userinfo_pass").hide();	
	}
	else
	{
		$("#olt_loid").hide();
		$("#olt_loid_psw").hide();
		$("#userinfo_pass").show();	
	}
	
	$("#Inform").attr("checked", (Tr069Config.Inform == "checked") ? true : false);
	$("#informInterval").val(Tr069Config.InformInterval);
	if (Tr069Config.AcsURL.length != 0)
		$("#acsURL").val(Tr069Config.AcsURL);
	else
		$("#acsURL").val('https:\/\/acs.ep.chinamobile.com\/rms-acs\/acs');
	$("#acsUser").val(Tr069Config.AcsUser);
	$("#acsPwd").val(Tr069Config.AcsPwd);
	$("#conreqpath").val(Tr069Config.conreqpath);
	$("#connReqUser").val(Tr069Config.ConnReqUser);
	$("#connReqPwd").val(Tr069Config.ConnReqPwd);
	$("#showSoap").attr("checked",(Tr069Config.showSoap == "1")? true: false);
	$("#disConReq").attr("checked",(Tr069Config.DisConReq == "1")? false: true);
	$("#tr069enable" + Tr069Config.Tr069Enable).attr("checked", true);

	if (Ont.DisableTr069 == 1)
	{
		$("#tr069enable0").attr("disabled", true);
		$("#tr069enable1").attr("disabled", true);
		$("#tr069enable2").attr("disabled", true);
		$("#mdwurl").attr("disabled", true);
		if (Ont.ProvinceCode == "GD")
			$("#acsurl").attr("disabled", false);
		else
			$("#acsurl").attr("disabled", true);
		$("#acsuser").attr("disabled", true);
		$("#acspwd").attr("disabled", true);
		$("#connrequser").attr("disabled", true);
		$("#connreqpwd").attr("disabled", true);
	}
	if (Ont.CurLoginUser == 1)
	{
		//$("#tr069_ssl").hide();
		$("#ITMS_SERVER").hide();
		$("#x_ITMS_SERVER").hide();
		$("#div_save").hide();	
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
<form id="form_69config" name="form_69config" method="post" action="/boaform/admin/formTR069Config">
<input id="XWebPageName" name="XWebPageName" value="tr069" type="hidden">



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY_ACS_PLATFORM); %>", "ITMS_SERVER");</script>
<div style="display: block;" id="x_ITMS_SERVER" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_TR069_CUSTOMER_CONFIGURE); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_INFORM); %>：</li>
		<li class="x_form_input"><input checked="checked" id="Inform" name="Inform" type="checkbox"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_INFORM_INTERVAL); %>：</li>
		<li class="x_form_input"><input value="43200" id="informInterval" name="informInterval" style="width: 80px; background-image: url(&quot;data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAQAAAC1HAwCAAAAC0lEQVR4nGP6zwAAAgcBApocMXEAAAAASUVORK5CYII=&quot;); cursor: pointer;" maxlength="6" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text">&nbsp;<% multilang(LANG_SECONDS); %></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption">ACS URL：</li>
		<li class="x_form_input">
		  <input id="acsURL" name="acsURL" maxlength="128" style="width:160px" type="text">
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption">ACS <% multilang(LANG_USERNAME); %>：</li>
		<li class="x_form_input"><input value="cpe" id="acsUser" name="acsUser" maxlength="63" style="width:160px" onkeypress="return OnKeyPress(event, X_INPUT_ID);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption">ACS <% multilang(LANG_PASSWORD); %>：</li>
		<li class="x_form_input"><input id="acsPwd" name="acsPwd" style="width: 160px; background-image: url(&quot;data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABAAAAAQCAYAAAAf8/9hAAACIUlEQVQ4EX2TOYhTURSG87IMihDsjGghBhFBmHFDHLWwSqcikk4RRKJgk0KL7C8bMpWpZtIqNkEUl1ZCgs0wOo0SxiLMDApWlgOPrH7/5b2QkYwX7jvn/uc//zl3edZ4PPbNGvF4fC4ajR5VrNvt/mo0Gr1ZPOtfgWw2e9Lv9+chX7cs64CS4Oxg3o9GI7tUKv0Q5o1dAiTfCgQCLwnOkfQOu+oSLyJ2A783HA7vIPLGxX0TgVwud4HKn0nc7Pf7N6vV6oZHkkX8FPG3uMfgXC0Wi2vCg/poUKGGcagQI3k7k8mcp5slcGswGDwpl8tfwGJg3xB6Dvey8vz6oH4C3iXcFYjbwiDeo1KafafkC3NjK7iL5ESFGQEUF7Sg+ifZdDp9GnMF/KGmfBdT2HCwZ7TwtrBPC7rQaav6Iv48rqZwg+F+p8hOMBj0IbxfMdMBrW5pAVGV/ztINByENkU0t5BIJEKRSOQ3Aj+Z57iFs1R5NK3EQS6HQqF1zmQdzpFWq3W42WwOTAf1er1PF2USFlC+qxMvFAr3HcexWX+QX6lUvsKpkTyPSEXJkw6MQ4S38Ljdbi8rmM/nY+CvgNcQqdH6U/xrYK9t244jZv6ByUOSiDdIfgBZ12U6dHEHu9TpdIr8F0OP692CtzaW/a6y3y0Wx5kbFHvGuXzkgf0xhKnPzA4UTyaTB8Ph8AvcHi3fnsrZ7Wore02YViqVOrRXXPhfqP8j6MYlawoAAAAASUVORK5CYII=&quot;); background-repeat: no-repeat; background-attachment: scroll; background-size: 16px 18px; background-position: 98% 50%;" maxlength="63" type="password"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CONSOLE_DISPLAY_SOAP_MESSAGE); %>：</li>
		<li class="x_form_input"><input checked="checked" id="showSoap" name="showSoap" type="checkbox"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CONNREQ_AUTH); %>：</li>
		<li class="x_form_input"><input checked="checked" id="disConReq" name="disConReq" type="checkbox"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CONNREQ_USERNAME); %>：</li>
		<li class="x_form_input"><input value="RMS" id="connReqUser" name="connReqUser" maxlength="63" style="width:160px" onkeypress="return OnKeyPress(event, X_INPUT_ID);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CONNREQ_PASSWORD); %>：</li>
		<li class="x_form_input"><input id="connReqPwd" name="connReqPwd" style="width: 160px; background-image: url(&quot;data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABAAAAAQCAYAAAAf8/9hAAACIUlEQVQ4EX2TOYhTURSG87IMihDsjGghBhFBmHFDHLWwSqcikk4RRKJgk0KL7C8bMpWpZtIqNkEUl1ZCgs0wOo0SxiLMDApWlgOPrH7/5b2QkYwX7jvn/uc//zl3edZ4PPbNGvF4fC4ajR5VrNvt/mo0Gr1ZPOtfgWw2e9Lv9+chX7cs64CS4Oxg3o9GI7tUKv0Q5o1dAiTfCgQCLwnOkfQOu+oSLyJ2A783HA7vIPLGxX0TgVwud4HKn0nc7Pf7N6vV6oZHkkX8FPG3uMfgXC0Wi2vCg/poUKGGcagQI3k7k8mcp5slcGswGDwpl8tfwGJg3xB6Dvey8vz6oH4C3iXcFYjbwiDeo1KafafkC3NjK7iL5ESFGQEUF7Sg+ifZdDp9GnMF/KGmfBdT2HCwZ7TwtrBPC7rQaav6Iv48rqZwg+F+p8hOMBj0IbxfMdMBrW5pAVGV/ztINByENkU0t5BIJEKRSOQ3Aj+Z57iFs1R5NK3EQS6HQqF1zmQdzpFWq3W42WwOTAf1er1PF2USFlC+qxMvFAr3HcexWX+QX6lUvsKpkTyPSEXJkw6MQ4S38Ljdbi8rmM/nY+CvgNcQqdH6U/xrYK9t244jZv6ByUOSiDdIfgBZ12U6dHEHu9TpdIr8F0OP692CtzaW/a6y3y0Wx5kbFHvGuXzkgf0xhKnPzA4UTyaTB8Ph8AvcHi3fnsrZ7Wore02YViqVOrRXXPhfqP8j6MYlawoAAAAASUVORK5CYII=&quot;); background-repeat: no-repeat; background-attachment: scroll; background-size: 16px 18px; background-position: 98% 50%;" maxlength="63" type="password"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CONNREQ_URL); %>：</li>
		<li class="x_form_input"><input type="text" id="conreqpath" name="conreqpath" maxlength="31" onkeypress="return OnKeyPress(event, X_INPUT_URL);" /></li>
	</ul>

<script type="text/javascript">WriteDivideLine();</script>
<div class="x_divide_line"></div>
<input id="tr069_action" name="tr069_action" value="" type="hidden">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CERTIFICATE_AUTH); %>:</li>
		<li class="x_form_input">
		<input name='certauth' value='0' type='radio' <% checkWrite("tr069-certauth-0"); %> > <% multilang(LANG_DISABLED); %>
			&nbsp;
		<input name='certauth' value='1' type='radio' <% checkWrite("tr069-certauth-1"); %> > <% multilang(LANG_ENABLED); %>
			&nbsp;
		</li>
	</ul>
	<p > 
					<input type="hidden" name="applyTr069Config" value="">
					<input type="hidden" name="ShowSoap" value="">
					<input type="hidden" name="DisConReq" value="">
					<input type="hidden" name="inform" value="">
					<input type="hidden" id="action" name="action" value="none">
					<input type="hidden" name="submit-url" value="/tr069.asp">
	</P>
</form>

<script language="javascript">
first("selectp","selectc","form_69config",0,0);
</script>
	<form action=/boaform/admin/formTR069CACert method="post" enctype="multipart/form-data"  name="ca_cert">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_UPLOAD_FILE_SELECT); %>：</li>
		<li class="x_form_input"><input id="binary" name="binary" type="file"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_UPLOAD_ACS_CERTIFICATE); %>：</li>
		<li class="x_form_input"><input id="uploadssl" value="<% multilang(LANG_UPLOAD_CERTIFICATE); %>" type="button" onclick="submit_CAcert()"></li>
	</ul>  
	<script>update_cert_info();</script> 
	</form>
	<br>
	<form action=/boaform/admin/formTR069CPECert method="post" enctype="multipart/form-data"  name="cpe_cert">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_UPLOAD_FILE_SELECT); %>：</li>
		<li class="x_form_input"><input id="binary1" name="binary1" type="file"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_UPLOAD_CPE_CERTIFICATE); %>：</li>
		<li class="x_form_input"><input id="uploadssl1" value="<% multilang(LANG_UPLOAD_CERTIFICATE); %>" type="button" onclick="submit_CPEcert()"></li>
	</ul>  
	<script>update_cert_info1();</script> 
	</form>
</div>
<div id="div_save" class="x_form_save">
	<input id="btn_save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" type="button" onclick = "return tr069_web_submit('sv');">
	<input id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" type="button" onclick = "onCancel()">
</div>
</div>



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_MENU_QUICK_REGISTER); %>", "olt_register");</script>
<div style="display: none;" id="x_olt_register" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_MENU_QUICK_REGISTER); %></div>
<div class="x_form_area">
<form id="form" action="/boaform/formUserReg_inside_menu" method="post" onsubmit="return on_submit_auth()">
				<div id="errordisplay">
				  <table height="200" cellspacing="0" cellpadding="0" border="0">
						<tr>
							<td>
							<span id="over_msg" style="display: none"><% multilang(LANG_ERROR_MESSAGE_REGISTER_FAIL); %></span>
							</td>
						</tr>
				   </table>
				   <table border="0" cellpadding="1" cellspacing="0">
					<tr>
					<td  id="back_error"><input type="button" value="<% multilang(LANG_BACK_TO_LOGIN); %>" onClick="location.href='/admin/login.asp';" ></td>&nbsp;&nbsp;
					</tr>
				   </table>
				</div>
			
				<div  id="normaldisplay">
				<label align="left">
				  <% multilang(LANG_PASSWORD_AUTHICATION_AND_ACS_SERVER_AUTHICATION); %>
				  </label>	
					<% UserInsideRegPage(); %>
				</div>
			<br>
			
			<input type="hidden" name="submit-url" value="/useregresult_pwd.asp">
		</form>

</div>
</div>


<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>





</body></html>
