<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">
.regbtn {
	-moz-user-select: none;
	background: #ffffff none repeat scroll 0 0;
	width: 300px;
	height: 50px;
	text-align: center;
	border-radius: 10px; /*这句就是重点，让边框变为圆角*/
	border: 1px solid #77CCE9; /*让边框变为1px宽度，直线，#CCC颜色*/
}
</style>
<script type="text/javascript">
<% initProductInfo(); %>


Ont.CurMainMenu = "quickset";
Ont.CurSubMenu = "quick_register";

function quick_sn()
{
	window.location.href = "quick_snreg.asp";
}

function quick_reg()
{
	window.location.href = "quick_reg.asp";
}

function WebInit()
{
	$("#div_save").hide();
	if(Ont.DisableLoidCfg == 0)
	{
		$("#pwdreg").hide();	
		$("#loidreg").show();
	}
	else
	{
		$("#pwdreg").show();	
		$("#loidreg").hide();	
	}
	
	$("#snreg").click(function(){
		quick_sn();
	});
	$("#pwdreg").click(function(){
		quick_reg();
	});
	$("#loidreg").click(function(){
		quick_reg();
	});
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
<div id="errmessage" class="x_message"></div>
<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<!--<script type="text/javascript">WriteMainTitle("设备认证", "quick_reg");</script>-->
<div id="x_quick_reg" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_MENU_QUICK_REGISTER); %></div>
<div class="x_form_area">

<div style="height: 50px">
</div>
<div id="reg_main">
<input type="button" id="snreg" name="snreg" class="regbtn" value="SN<% multilang(LANG_CERTIFICATION); %>" style="font-size:20px;color:#77CCE9;" onmouseover="this.style.backgroundColor='#77CCE9';this.style.color='white';" onmouseout="this.style.backgroundColor='';this.style.color='#77CCE9';"/></br></br>
<input type="button" id="pwdreg" name="pwdreg" class="regbtn" value="PASSWORD<% multilang(LANG_CERTIFICATION); %>" style="font-size:20px;color:#77CCE9;" onmouseover="this.style.backgroundColor='#77CCE9';this.style.color='white';" onmouseout="this.style.backgroundColor='';this.style.color='#77CCE9';"/>
<input type="button" id="loidreg" name="loidreg" class="regbtn" value="LOID<% multilang(LANG_CERTIFICATION); %>" style="font-size:20px;color:#77CCE9;" onmouseover="this.style.backgroundColor='#77CCE9';this.style.color='white';" onmouseout="this.style.backgroundColor='';this.style.color='#77CCE9';"/>
</div>

</div>
</div>


<div id="div_save" class="x_form_save">
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_CONFIRM); %>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


