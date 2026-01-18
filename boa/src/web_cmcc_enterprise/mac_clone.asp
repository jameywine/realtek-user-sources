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
<style type="text/css">
.X_MACCLONE_LI {
	width: 530px;
	height: 250px;
}
</style>

<script type="text/javascript">
Ont.CurMainMenu = "admin";
Ont.CurSubMenu  = "mac_clone";

<% initProductInfo(); %>

var WanStatus = {
	WanList : []
};

var WanNum = 0;
<% listWanMacClone(); %>

function WebInit()
{		
	var wan_index = $("#wanIndex").get(0).selectedIndex;
	$("#wan_mac_clone").get(0).selectedIndex = WanStatus.WanList[wan_index].cloneEnable;
	
	$("#btn_flush").click(function(){
		document.location.href = document.location.href;
	});
	
	$("#btn_save").click(function() {
		mac_clone_submit();
	});
	
	$("#wanIndex").change(function() {
		wan_index = $("#wanIndex").get(0).selectedIndex;
		$("#wan_mac_clone").get(0).selectedIndex = WanStatus.WanList[wan_index].cloneEnable;
	});
	
	showMacCloneTable();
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

function mac_clone_submit()
{	
	$("#form2").submit();
}

function showMacCloneTable(){
	var TR = "";
	TR += '<table id="MacCloneTable" class="x_table">\n';
	TR += '<tr>\n';
	TR += '<th>接口名称</th>\n';
	TR += '<th>启用</th>\n';
	TR += '<th>mac</th>\n';
	TR += '</tr>\n';
	for (var i = 0; i < WanNum; i++)
	{
		TR += '<tr>\n';
		TR += '<td>' + WanStatus.WanList[i].name + '</td>';
		TR += '<td>' + WanStatus.WanList[i].cloneEnable + '</td>';
		TR += '<td>' + WanStatus.WanList[i].mac + '</td>';
		TR += '</tr>\n';
	}
	TR += '</table>'
	$("#mac_clone_info").html(TR);
	RecalcDynamicTableHeight("MacCloneTable");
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
<div id="errmessage" class="x_message"></div>
<form id="form1" action="/boaform/admin/formMacClone" method="post">

<script type="text/javascript">WriteMainTitle("MAC克隆", "id_mac_clone");</script>
<div id="x_id_mac_clone" class="x_main_content">

<input type="hidden" id="diag_action" name="diag_action" value="" />

<div class="x_sub_title">MAC克隆</div>
<div class="x_form_area">

	<ul class="x_form_line">
		<li class="x_form_caption">WAN MAC克隆</li>
		<li class="x_form_input">
			<span><input name="macCloneEnable" value="0" type="radio" <% checkWrite("clone_disable"); %>/>禁用</span>
			<span><input name="macCloneEnable" value="1" type="radio" <% checkWrite("clone_enable"); %>/>启用</span>
		</li>
	</ul>
	
	 <div class="x_form_save">
		<input type="submit" id="btn_mac_clone" class="btn_save" value="确定" />
		<input type="button" id="btn_flush" class="btn_cancel" value="取消" />
		<input type="hidden" name="submit-url" value="/mac_clone.asp">
	</div> 
	
</div>
</div>
</form>

<script type="text/javascript">WriteMainTitle("配置情况", "id_mac_clone_info");</script>
<div id="x_id_mac_clone_info" class="x_main_content">

<div class="x_sub_title">配置情况</div>
<div class="x_form_area">
<script type="text/javascript">WriteDynamicTable("", "mac_clone_info");</script>
</div>

</div>

<!--- view log--->
<form id="form2" action="/boaform/admin/formMacCloneConfig" method="post">
<script type="text/javascript">WriteMainTitle("MAC克隆配置", "id_clone_config");</script>
<div id="x_id_clone_config" class="x_main_content">
<div class="x_sub_title">MAC克隆配置</div>
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('MAC克隆配置');" onmouseout="$H();">
		<li class="x_form_caption">选择WAN连接：</li>
		<li class="x_form_input">
			<select id="wanIndex" name="wanIndex">
			<% checkWrite("wan-macclone-name"); %>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('启用MAC克隆.');" onmouseout="$H();">
		<li class="x_form_caption">启用MAC克隆：</li>
		<li class="x_form_input"><select id="wan_mac_clone" name="wan_mac_clone" style="width:60px" >
		<option value="0" selected="selected">关闭</option>
		<option value="1">开启</option>
		</select>
		</li>
	</ul>
	 <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption">MAC 地址：</li>
		<li class="x_form_input"><input id="clone_mac" name="clone_mac" style="width:160px" onkeypress="return OnKeyPress(event, X_INPUT_MAC);" type="text"></li>
	</ul>
	<ul class="x_form_line">
		<li class="X_MACCLONE_LI">
			<input type="submit" id="btn_save" class="btn_save" value="确定" />
			<input type="button" id="btn_cancel" class="btn_cancel" value="取消" />
		</li>
	</ul>
	<input type="hidden" id="action" name="action" value="none">
	<input type="hidden" name="submit-url" value="/mac_clone.asp">
</div>
</div>
</form>


<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
<%addHttpNoCache();%>
</html>


