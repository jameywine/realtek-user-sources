
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">

<% initProductInfo(); %>

var UrlFltCfg = {
	UrlFltEnable : 1,
	UrlFltMode : 1,
	UrlFltModeflag : 0,
	UrlFltList : []
}

<% initEnterprisePageURL(); %>

</script>

<script type="text/javascript">

Ont.CurMainMenu = "security";
Ont.CurSubMenu = "url_filter";

function FreshTable()
{
	var table = "";
	
	table += '<table id="UrlFltBindTable" class="x_table">\n';
	table += '<tr>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_FILTER_MODE); %></th>\n';
	table += '<th style="width: 40%;"><% multilang(LANG_URL_ADDRESS); %></th>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_SCHEDULE_RULE); %></th>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_DELETE); %></th>\n';
	table += '</tr>\n';
	table += '</table>\n';

	$("#UrlFltTableContainer").html(table);
	$("#urlfltlist").val("");	
	
	$.each(UrlFltCfg.UrlFltList, function(ui, uv) {
		var row = $("#UrlFltBindTable").get(0).insertRow($("#UrlFltBindTable").get(0).rows.length);
		if(uv.Urlentrymode == "1")
			row.insertCell(row.cells.length).innerHTML = "<% multilang(LANG_WHITE_LIST); %>";
		else
			row.insertCell(row.cells.length).innerHTML = "<% multilang(LANG_BLACK_LIST); %>";
		row.insertCell(row.cells.length).innerHTML = uv.URL;
		row.insertCell(row.cells.length).innerHTML = uv.Schedule;
		row.insertCell(row.cells.length).innerHTML = '<input type="button" value="<% multilang(LANG_DELETE); %>" onclick="DeleteUrlFltBind(this);" />';
	});
	   
	$("#UrlFltBindTable tbody tr:odd").addClass("x_td1"),
	$("#UrlFltBindTable tbody tr:even").addClass("x_td2")

	$("#urlfltlist").val(JSON.stringify(UrlFltCfg.UrlFltList));
	RecalcHelpHeight();
}


function DeleteUrlFltBind(r)
{
	var row = r.parentNode.parentNode.rowIndex;
	for (var i = row-1; i < UrlFltCfg.UrlFltList.length; i++ )
	{
		UrlFltCfg.UrlFltList[i] = UrlFltCfg.UrlFltList[i+1];
	}
	UrlFltCfg.UrlFltList.pop();
	FreshTable();
}

function HaveSameUrl(URL)
{	
	var flag = 0;
	$.each(UrlFltCfg.UrlFltList, function(mi, mv) {
		if(mv.URL == URL)
		{
			flag = 1;			
			return false;
		}
	});
	
	if (flag)
	{
		return true;
	}
	return false;
}

function AddUrlFltBind()
{
	if(UrlFltCfg.UrlFltList.length>=32)
	{
		alert('<% multilang(LANG_ERROR_URL_RULE_EXCEEDED); %>');
		return;
	}

	var obj = new Object();
	if ($("#todurladd").val().length > 128)
	{
		alert( '<% multilang(LANG_ERROR_URL_RULE_LENGTH); %>');
		return;
	}
	else if ($("#todurladd").val() == '')
	{
		alert( '<% multilang(LANG_ERROR_URL_INPUT_ERROR); %>');
		return;
	}

	if(HaveSameUrl($("#todurladd").val()))
	{
		alert( '<% multilang(LANG_ENTRY_ALREADY_EXISTS); %>');
		return;	
	}
	
	obj.URL = $("#todurladd").val();
	obj.Schedule = $("#schedList1").find("option:selected").text();
	obj.ScheduleIdex = $("#schedList1").val();
	obj.Urlentrymode = $("#urlentrymode").val();
	UrlFltCfg.UrlFltList.push(obj);
	FreshTable();

}

function changemode()
{
	$("#urlfltenable").attr("checked", (1 == UrlFltCfg.UrlFltEnable) ? true : false);
	$("#urlfltmode").get(0).selectedIndex = UrlFltCfg.UrlFltMode;
}

function doConSel()
{
	if(UrlFltCfg.UrlFltModeflag)
	{	
		if(!confirm("<% multilang(LANG_CONFIRM_URL_MODE_CHANGE); %>"))
		{
			if(parseInt($("#urlfltmode").val())) 
			{
				$("#urlfltmode").val(0);
				return ;
			}
			else  
			{
				$("#urlfltmode").val(1);
				return;
			}
		}
		else
		{
			UrlFltCfg.UrlFltList.splice(0,UrlFltCfg.UrlFltList.length);
			FreshTable();		
		}
		
	}
	$("#urlentrymode").empty();
	if (parseInt($("#urlfltmode").val()))
	{
		$("#urlentrymode").append('<option value="1"><% multilang(LANG_WHITE_LIST); %></option>');
	}
	else
	{
		$("#urlentrymode").append('<option value="0"><% multilang(LANG_BLACK_LIST); %></option>');
	}
	
}

function urlfilter_web_submit()
{
	$("#XForm").submit();
}

function WebInit()
{
	RecalcHelpHeight();
	changemode();
	FreshTable();
	doConSel();
	UrlFltCfg.UrlFltModeflag = 1; 

	$("#urlfltmode").change(function(){	
		doConSel();
	});
	$("#urlfltadd").click(function(){	
		AddUrlFltBind();
	});
	$("#btn_save").click(function(){
		urlfilter_web_submit();
	});
	$("#btn_cancel").click(function(){
		reFresh();
	});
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
	$("#XForm").attr("action", "/boaform/admin/" + Ont.CurSubMenu + "_Form");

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


<script type="text/javascript">WriteMainTitle("<% multilang(LANG_MENU_SECURITY_URLFILTER); %>", "url_filter");</script>
<div id="x_url_filter" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_URL_FILTERING); %></div>
<div class="x_form_area">
 
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();" >
		<li class="x_form_caption"><% multilang(LANG_URL_FILTERING_ENABLE); %>：</li>
		<li class="x_form_input">
			<input type="checkbox" id="urlfltenable" name="urlfltenable" />
		</li>
	</ul>
  <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_URL_ADDRESS); %>：</li>
		<li class="x_form_input">
      	<input type='text' id='todurladd' maxlength="63" style="width:160px" onkeypress="return OnKeyPress(event, X_INPUT_URL);" />
		</li>
  </ul>
  <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SCHEDULE_RULE); %>：</li>
		<li class="x_form_input">
  			<select id="schedList1" name="schedList1" style="width:130px;">
			<% schedList_select(); %>
			</select>
		</li>
  </ul>
  <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_FILTER_MODE); %>：</li>
		<li class="x_form_input">
	     	<select id="urlentrymode" size="1" style="width:80px">
			<option value="1"></option>
			</select>
		</li>
  </ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"></li>
		<li class="x_form_input"><input type="button" id="urlfltadd" class="btn_save" style="width: 80px;" value="<% multilang(LANG_ADD); %>" />
		<input type='hidden' id='urlfltlist' name='urlfltlist' /></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();" >
		<li class="x_form_caption"><% multilang(LANG_URL_FILTERING_RULE); %>：</li>
		<li class="x_form_input">
     	<select id="urlfltmode" name="urlfltmode" size="1" style="width:80px">
        <option value="0"><% multilang(LANG_ALLOW); %></option>
        <option value="1"><% multilang(LANG_DENY); %></option>
		</select>
		</li>
  </ul>

<div id="UrlFltTableContainer">
</div>

</div>
</div>


<div id="div_save" class="x_form_save">
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
	<input type="hidden" name="submit-url" value="/url_filter.asp">
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


