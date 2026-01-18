<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<title>中国移动融合企业网关</title>
<meta http-equiv="Content-Type" content="text/html; charset=utf-8" />
<link href="style/ont.css" type="text/css" rel="stylesheet" />
<script type="text/javascript" src="js/jquery.js"></script>
<script type="text/javascript" src="js/common.js"></script>
<script type="text/javascript" src="js/menu_dir.js"></script>
<script type="text/javascript" src="js/menu.js"></script>
<script type="text/javascript" src="js/url.js"></script>
<link rel="stylesheet" type="text/css" href="/style/quick_reg.css">

<script type="text/javascript">
//<![CDATA[
<% initProductInfo(); %>
var over;
var loid;
var password;
var registered;
var provinceType;
var pageIndex=0;
var loid_allow_empty = <% checkWrite("loid_allow_empty"); %>;
var loid_enable = <% getInfo("web_loid_enable"); %>;
<% initE8clientUserRegPage(); %>
var UserInfoCfg = {
	password : ""
}
UserInfoCfg.loid = "";
UserInfoCfg.password = "11111";


var LoidConfig = {};
LoidConfig.loid = "";
LoidConfig.password = "";
LoidConfig.preserv_previous_loid = "";


Ont.CurMainMenu = "quickset";
Ont.CurSubMenu = "quick_register";

function quick_reg()
{
	if(Ont.DisableLoidCfg == 0)
	{
		if ($("#username").val().length < 1)
		{
			alert("请输入正确的逻辑ID，不能为空!");
			$("#username").focus();
			return false;
		}
	}
	else
	{
		if ($("#password").val().length == 0)
		{
			alert("请输入密码!");
			$("#password").focus;
			return;
		}
	}
	
	if($("#password").val() == "******" )
	{
		$("#password").val(UserInfoCfg.password);	
	}

	$("#form3").submit();
}

function WebInit()
{
	$("#div_save").hide();
	if(registered == 1) {
		$("#errordisplay1").show();
		$("#registered_msg1").show();
		$("#pwd_reg").hide();
		$("#loid_reg").hide();
		$("#savebtn").hide();
		$("#div_save").hide();
	}
	else
	{
		$("#errordisplay1").hide();
		$("#registered_msg1").hide();
		if(Ont.DisableLoidCfg == 0)
		{
			$("#loid_reg").show();	
			$("#pwd_reg").hide();
			$("#reg_action").val("loid_reg");
		}
		else
		{
			$("#loid_reg").hide();	
			$("#pwd_reg").show();
			$("#reg_action").val("tr069_reg");
		}
	
		$("#username").val(LoidConfig.loid);
		$("#password1").val(LoidConfig.password);
		if(UserInfoCfg.password)
		{	
			$("#password").val("******");		
		}
	
		$("#savebtn").click(function(){
			quick_reg();
		});
	}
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
	var webdevicename=Ont.Webdevicename + "融合企业网关";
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
		<div id="dev_info">终端型号：<span id="device_name"></span></div>
		<div id="user_info">欢迎您，<span id="login_username">admin</span>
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

<form id="form3" name="form3" method="post" action="/boaform/formUserReg_inside_menu_pwd">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />


<input id="reg_quick" name="reg_quick" type="hidden" value="reg_quick" />
<input id="reg_action" name="reg_action" type="hidden" value="" />
<div id="x_quicksn_reg" class="x_main_content">
<div class="x_sub_title">设备认证</div>
<div class="x_form_area">

<div style="height: 50px">
</div>
<div id="passwordTab">
		<div align="center" id="errordisplay1" name="errordisplay1">
			<p id="registered_msg1">
				<br><br><br><br><br>
				<font color="#77CCE9" size="5" align="left">✔ 认证成功!</font>
			</p>	
		</div>
	</div>
<div id="reg_act">
	<div id="loid_reg">
		<input type="text" id="username" name="username" class="reg_btn" placeholder="请输入逻辑ID" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" style="font-size:20px;color:#77CCE9;" onmouseover="this.style.backgroundColor='#77CCE9';this.style.color='white';" onmouseout="this.style.backgroundColor='';this.style.color='#77CCE9';"/></br></br>
		<input type="password" id="password1" name="password1" class="reg_btn" placeholder="请输入逻辑ID密码" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" style="font-size:20px;color:#77CCE9;" onmouseover="this.style.backgroundColor='#77CCE9';this.style.color='white';" onmouseout="this.style.backgroundColor='';this.style.color='#77CCE9';"/></br></br>
	</div>
	<div id="pwd_reg">
		<input type="password" id="password" name="password" class="reg_btn" placeholder="请输入PASSWORD" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" style="font-size:20px;color:#77CCE9;" onmouseover="this.style.backgroundColor='#77CCE9';this.style.color='white';" onmouseout="this.style.backgroundColor='';this.style.color='#77CCE9';"/></br></br>
	</div>
	<input type="button" id="savebtn" name="savebtn" class="savebtn" value="完成" style="font-size:20px;color:#77CCE9;" onmouseover="this.style.backgroundColor='#77CCE9';this.style.color='white';" onmouseout="this.style.backgroundColor='';this.style.color='#77CCE9';"/>
	<input type="hidden" name="submit-url" value="/quick_snreg.asp">
</div>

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


