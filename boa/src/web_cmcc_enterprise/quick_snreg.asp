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
	 var init = 0;
	 var cellwidth= 4;
	 var cellheight= 10; 
	 var progresscolor = '#2bbdd4';  
	 
	 
	 var totalcell=100;
	 var tablewidth=totalcell*cellwidth;	 
	 
   function createTable() {
       var t = document.createElement('table');
	   t.setAttribute('border', '0');
	   t.setAttribute('bordercolor', progresscolor);
	   t.setAttribute('id', 'tbl');
	   t.setAttribute('cellspacing', '0');
	   t.setAttribute('cellpadding', '0');
	   t.style.height = cellheight+"px";
	   t.style.width = tablewidth+"px";
	   
	   
       for (var i = 0; i < 1; i++) {
        var r = t.insertRow(0);

        for (var j = 0; j < totalcell; j++) {
			var c = r.insertCell(0);
			c.style.height = cellheight+"px";
			c.style.width = cellwidth+"px";
        }
       }
      
       var divtable =  document.getElementById('table1');
	   divtable.appendChild(t);
	   divtable.style.height = cellheight+"px";
	   divtable.style.width = tablewidth+"px";
	  // document.form1.style.width=tablewidth+"px";
	  	document.getElementById('progress_id').style.display = 'none';

   }
   var bar = 0;
	function count(){
	bar= bar+1
	var table=document.getElementById("tbl");	
	for(i=0; i< bar; i++){
	  var c = table.rows[0].cells[i];
	  c.style.backgroundColor = progresscolor;
	}
	document.form1.percent.value=bar+"%";
	if (bar<totalcell)
	{setTimeout("count()",200);}
	else
	{window.location = "#";}
}

function setProgressVal(val){
	
	pecent_val = val;
	var table=document.getElementById("tbl");	
	for(i=0; i< pecent_val; i++){
	  var c = table.rows[0].cells[i];
	  c.style.backgroundColor = progresscolor;
	}
	//document.form1.percent.value=pecent_val+"%";
}

function setProgressDone(){
	setProgressVal(0);
	document.getElementById('progress_id').style.display = 'none';
}

function hideProgress(){
	document.getElementById('progress_id').style.display = 'none';
}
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
function on_init()
{	
	var ok = document.getElementById("ok");	
	if (ok) 
	{		
		if (window.top != window.self) 
		{			
		// in a frame			
		ok.style.display = "none";		
		}
		else 
		{			
			// the topmost frame			
			ok.style.display = "";		
		}	
	}	
	var id_return = document.getElementById("return");	
	if(!id_return && !ok)		
	setTimeout(function(){		   
	window.location.reload(true);		
	}, 5000);
}
</script>
</head>
<body id="x_root_body" onload="on_init()">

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

<form id="form1">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<!--<script type="text/javascript">WriteMainTitle("设备认证", "quick_reg");</script>-->
<div id="x_quick_reg" class="x_main_content">
<div class="x_sub_title">设备认证</div>
<div class="x_form_area">

<div style="height: 50px">
</div>
<div id="reg_main" style="color: #77CCE9;">
	<% loginQuickRegisterResult(); %>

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


