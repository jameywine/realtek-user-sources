<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">
function skip () { this.blur(); }
function addClick(obj)
{
	if (!checkMac($("#mac").val(), 1))
		return false;

	obj.isclick = 1;
	return true;
}

function disableDelButton()
{
	$("#deleteSelFilterMac").attr("disabled", true);
	$("#deleteAllFilterMac").attr("disabled", true);
}

function enableAc()
{
  $("#mac").attr("disabled", false);
}

function disableAc()
{
  $("#mac").attr("disabled", true);
}

function updateState()
{
  if(wlanDisabled || wlanMode == 1 || wlanMode ==2){
	disableDelButton();
	//$("#reset").attr("disabled", true);
	$("#setFilterMode").attr("disabled", true);
	$("#addFilterMac").attr("disabled", true);
	$("#wlanAcEnabled").attr("disabled", true);
  	disableAc();
  } 
  else{
	if ($("#wlanAcEnabled").get(0).selectedIndex){
		//$("#reset").attr("disabled", false);
		$("#addFilterMac").attr("disabled", false);
		enableAc();
    }
    else {
		//$("#reset").attr("disabled", true);
		$("#addFilterMac").attr("disabled", true);
		disableAc();
    }
  }
}

function on_submit(obj)
{
	obj.isclick = 1;
	return true;
}

function deleteClick(obj)
{
	if ( !confirm('您确定要删除这个项目?') ) {
		return false;
	}
	else{
		obj.isclick = 1;
		return true;
	}
}
        
function deleteAllClick(obj)
{
	if ( !confirm('您确定要删除所有项目?') ) {
		return false;
	}
	else{
		obj.isclick = 1;
		return true;
	}
}

function appendWlanIdxToUrl()
{
	var url = $("input[name='submit-url']").val()+"?wlan_idx="+$("input[name='wlan_idx']").val();
	$("input[name='submit-url']").val(url);
}

function GetURLParameter(sParam)
{
	var sPageURL = decodeURIComponent(window.location.search.substring(1));
	var sURLVariables = sPageURL.split('&');
	for (var i = 0; i < sURLVariables.length; i++)
	{
		var sParameterName = sURLVariables[i].split('=');
		if (sParameterName[0] == sParam)
		{
			$("input[name='wlan_idx']").val(sParameterName[1]);
			if(sParameterName[1]=="1")
				$(".x_sub_title").text("MESH 5G ACL");
			else
				$(".x_sub_title").text("MESH 2G ACL");
			appendWlanIdxToUrl();
			return;
		}
	}
}

</script>

<script type="text/javascript">

Ont.CurMainMenu = "network";
Ont.CurSubMenu  = "wifi_mesh_acl";

<% initProductInfo(); %>

function WebInit()
{
	GetURLParameter('wlan_idx');
	
	$("#addFilterMac").click(function(){
		return addClick(this);
	});
	
	$("#setFilterMode").click(function() {
		return on_submit(this);
	});
	
	$("#deleteSelFilterMac").click(function() {
		return deleteClick(this);
	});
	
	$("#deleteAllFilterMac").click(function() {
		return deleteAllClick(this);
	});
}

function WebCheckWlanIdx()
{
	var title = $(".x_main_title_active").attr("id");
	var index = title.charAt(title.length-1);

	WriteWlanIdx(index);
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

	//$S("XWebPageName", Ont.CurSubMenu);
	//$("#XForm").attr("action", "/boaform/admin/formMeshSetup");

	setTimeout(function(){window.top.location.href = "logout.html";}, Ont.LogoutTimeout);
	
	$("#logout").click(function() {
		window.top.location.href = "logout.html";
	});
	//$("#btn_cancel").click(function() {
	//	onCancel();
	//});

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
	window.location.href = $("input[name='submit-url']").val();
	//window.location.reload();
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

<div id="x_wlan_mesh_acl" class="x_main_content">
<div class="x_sub_title">MESH ACL</div>

<form action=/boaform/admin/formMeshACLSetup method=POST name="formMeshACLAdd">
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('模式');" onmouseout="$H();">
		<li class="x_form_caption">模式：</li>
		<li class="x_form_input">
			<select id="wlanAcEnabled" name="wlanAcEnabled" style="width:200px">
				<option value="0" selected="selected">关闭</option>
				<option value="1">允许列</option>
				<option value="2">禁止列</option>
			</select>
		</li>
	</ul>
</div>

<div id="div_save" class="x_form_save">
	<input type="submit" class="btn_save" id="setFilterMode" name="setFilterMode" value="应用" />
</div>

<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('MAC地址');" onmouseout="$H();">
		<li class="x_form_caption">MAC地址：</li>
		<li class="x_form_input"><input type="text" id="mac" name="mac" size="15" maxlength="12" /> (ex. 00E086710502)
		</li>
	</ul>
</div>

<div id="div_save" class="x_form_save">
	<input type="text" style="display: none;" name="wlan_idx" value="0" />
	<input type="hidden" value="/wifi_mesh_acl.asp" name="submit-url" />
	<input type="submit" class="btn_save" id="addFilterMac" name="addFilterMac" value="新增" />
	<!--<input type="button" class="btn_cancel" id="reset" name="reset" value="重置" />-->
</div>

</form>

<form action=/boaform/admin/formMeshACLSetup method=POST name="formMeshACLDel">
<div class="x_form_area">
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<% wlMeshAcList(); %>
	</table>
</div>

<div id="div_save" class="x_form_save">
	<input type="text" style="display: none;" name="wlan_idx" value="0" />
	<input type="hidden" value="/wifi_mesh_acl.asp" name="submit-url" />
	<input type="submit" class="btn_save" value="删除所选" id="deleteSelFilterMac" name="deleteSelFilterMac" />
	<input type="submit" class="btn_save" value="全部删除" id="deleteAllFilterMac" name="deleteAllFilterMac" />
</div>
 <script>
 	<% checkWrite("wlanMeshAclNum"); %>
 	<% initPage("wlmeshactrl"); %>
 	updateState();
 </script>

</form>

</div>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div> <!-- end of div[maincontent] -->

</div> <!-- end of div[container] -->

</body>
</html>

