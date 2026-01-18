
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">
</style>

<script type="text/javascript">

Ont.CurMainMenu = "admin";
Ont.CurSubMenu  = "user";

var UserInfo = {
	UserName	: "user",
	PwdError	: 0
};

<% initProductInfo(); %>
 UserInfo.PwdError=0;

 UserInfo.UserName= "<% getInfo("normal-user"); %>";
 
var rcs = new Array();
<% AccountList(); %>

function on_chkclick(index)
{
	if(index < 0 || index >= rcs.length)
		return; 
	rcs[index].select = !rcs[index].select;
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

function WebInit()
{
	user_web_init();
	
	$("#newPasswd").blur(function(){
		user_web_check_new_password();
	});
	$("#affirmPasswd").blur(function(){
		user_web_check_new_password();
	});
	$("#btn_save").click(function(){
		user_web_submit();
	});
	$("#btn_new").click(function(){
		on_submit_add();
	});
	$("#btn_delete").click(function(){
		on_submit_delete();
	});
}

function on_submit_add()
{
	if (document.XForm.newUserName.value.length <= 0) {
		$("#alertnewUserName").html("<% multilang(LANG_INVALID_USER_NAME); %>");
		$("#alertnewUserName").attr("color","red");
		document.XForm.newUserName.focus();
		return false;
  	}
	else
	{
		$("#alertnewUserName").html("");
		$("#alertnewUserName").attr("color","black");
	}
	
	if (includeSpace(document.XForm.newUserName.value)|| !checkString(document.XForm.newUserName.value)) {
		$("#alertnewUserName").html("<% multilang(LANG_INVALID_USER_NAME); %>");
		$("#alertnewUserName").attr("color","red");		
		document.XForm.newUserName.focus();
		return false;
	}
	else
	{
		$("#alertnewUserName").html("");
		$("#alertnewUserName").attr("color","black");
	}
	
	if (document.XForm.newPasswd.value.length <5 || document.XForm.newPasswd.value.length > 25){ 
		$("#passwordlength").html("<% multilang(LANG_INVALID_PASSWORD); %>");
		$("#passwordlength").attr("color","red");
		return false;
	}
	else
	{
		$("#passwordlength").html("");
		$("#passwordlength").attr("color","black");
	}
	
	if (includeSpace(document.XForm.newPasswd.value) || !checkString(document.XForm.newPasswd.value)) {
		$("#alertpassword").html("<% multilang(LANG_INVALID_PASSWORD); %>");
		$("#alertpassword").attr("color","red");
		document.XForm.newPasswd.focus();
		return false;
	}
	else
	{
		$("#passwordlength").html("");
		$("#passwordlength").attr("color","black");
	}
	
   if (document.XForm.newPasswd.value != document.XForm.affirmPasswd.value) {
		$("#alertpassword").html("<% multilang(LANG_WARNING_UNMATCHED_PASSWORD); %>");
		$("#alertpassword").attr("color","red");		
		document.XForm.affirmPasswd.focus();
		return false;
	}
	else
	{
		$("#alertpassword").html("");
		$("#alertpassword").attr("color","black");
	} 
	if (document.XForm.logoutTime.value<60 ||document.XForm.logoutTime.value>60000) {
		$("#alertlogoutTime").html("<% multilang(LANG_INFO_LOGOUT_TIME_INTERVAL); %>");
		$("#alertlogoutTime").attr("color","red");		
		document.XForm.affirmPasswd.focus();
		return false;
	}
	else
	{
		$("#alertlogoutTime").html("");
		$("#alertlogoutTime").attr("color","black");
	}
	
	document.XForm.action.value = "add";
	document.XForm.submit();  
	return true;

}

function on_submit_delete()
{
	var index = parseInt(document.XForm.username.value);
	if(Ont.CurLoginUser < 3 && 0 == $("#oldPasswd").val().length){
			alert("<% multilang(LANG_WARNING_EMPTY_OLD_PASSWORD); %>");
			return false;
	}

	if (index==rcs.length){
		alert("'CMCCAdmin' <% multilang(LANG_SORRY_THE_ACCOUNT_CANNOT_BE_DELETED); %>");
		return false;
	}
	if (rcs.length <=0){
		alert("<% multilang(LANG_ERROR_CANT_DELETE_ACCOUNT_ANYMORE); %>");
		return false;
	}
	document.XForm.action.value = "delete";
	document.XForm.submit(); 
}

function user_web_submit()
{
	var index = parseInt(document.XForm.username.value);
	if(Ont.CurLoginUser < 3 && 0 == $("#oldPasswd").val().length){
			alert("<% multilang(LANG_WARNING_EMPTY_OLD_PASSWORD); %>");
			return false;
	}

	var select=0;
	if (Ont.CurLoginUser < 3 && index==rcs.length)
	{
		alert("'CMCCAdmin' <% multilang(LANG_SORRY_THE_ACCOUNT_CANNOT_BE_DELETED); %>");
		return false;
	}
	
	if(user_web_check_new_password())
	{
		if (document.XForm.logoutTime.value<60 ||document.XForm.logoutTime.value>60000) {
			$("#alertlogoutTime").html("<% multilang(LANG_INFO_LOGOUT_TIME_INTERVAL); %>");
			$("#alertlogoutTime").attr("color","red");		
			document.XForm.logoutTime.focus();
			return false;
		}
		else
		{
			$("#alertlogoutTime").html("");
			$("#alertlogoutTime").attr("color","black");
		}	
		document.XForm.action.value = "modify";
		document.XForm.submit();
		return true;
	}
	return false;
}

function InitAccountList()
{
	sji_docinit(document);
	if(Accountlist.rows){while(Accountlist.rows.length > 2) lstrc.deleteRow(1);}

	for(var i = 0; i < rcs.length; i++)
	{
		var row = Accountlist.insertRow(i + 2);
		
		row.nowrap = true;
		row.vAlign = "top";
		row.align = "center";
		var cell = row.insertCell(0);
		cell.innerHTML = rcs[i].userName;
		cell = row.insertCell(1);
		if(rcs[i].privilege == 0)
			cell.innerHTML = "<% multilang(LANG_USERADMIN); %>";
		else if(rcs[i].privilege == 1)
			cell.innerHTML = "admin";
		else
			cell.innerHTML = "<% multilang(LANG_SUPERADMIN); %>";
		cell = row.insertCell(2);
		cell.innerHTML = rcs[i].logouttime;
	}
}

function if_ValueChange()
{
	sji_docinit(document);
	var CurUsernameIndex = parseInt(document.XForm.username.value);
	if(CurUsernameIndex< rcs.length){
		document.XForm.logoutTime.value=rcs[CurUsernameIndex].logouttime;
	}
	else{
		document.XForm.logoutTime.value=300;
	}

	if (CurUsernameIndex=rcs.length)
	{
		$("#old_password").show();
		$("#line_newUserName").hide();
	}
	else
	{
		if(Ont.CurLoginUser == 3)	// super user
			$("#old_password").hide();
		else
			$("#old_password").show();

		$("#line_newUserName").show();
	}
}
  

function user_web_init()
{
	$("#username").val(UserInfo.UserName);
/*	
	if(2 == Ont.CurLoginUser || 3 == Ont.CurLoginUser){
		$("#old_password").hide();
	}
*/
	if(UserInfo.PwdError)
	{
		$("#password_erro_div").show();
		$("#password_erro").html("<% multilang(LANG_INCORRECT_OLD_PASSWORD_PLEASE_TRY_IT_AGAIN); %>");
		$("#password_erro").attr("color","red");
	}

	InitAccountList();
	if_ValueChange();
}

function user_web_check_new_password()
{
	var password=$("#newPasswd").val();
	var password2=$("#affirmPasswd").val();
	var regNumber = /\d+/;
	var regString = /[a-zA-Z]+/;
	var regSpecialString = /[(\ )(\~)(\!)(\@)(\#) (\$)(\%)(\^)(\&)(\*)(\()(\))(\-)(\_)(\+)(\=) (\[)(\])(\{)(\})(\|)(\\)(\;)(\:)(\')(\")(\,)(\.)(\/)(\`) (\<)(\>)(\?)(\)]+/
	
	if(password.length < 8 || password.length > 24)
	{
		$("#passwordlength").html("<% multilang(LANG_ERROR_PASSWORD_LENGTH_SHOULD_BE_8_24_CHARACTERS); %>");
		$("#passwordlength").attr("color","red");
		return false;
	}
	else
	{
		$("#passwordlength").html("");
	}

	if(!regNumber.test(password) || !regString.test(password) || !regSpecialString.test(password))
	{
		$("#passwordlength").html("<% multilang(LANG_ERROR_PASWWORD_MUST_CONTAIN_AT_LEAST_ONE_DIGIT_09_AND_ONE_LETTER_AZ_AZ_AND_ONE_SPECIAL_CHARACTER); %>");
		$("#passwordlength").attr("color","red");
		return false;
	}
	else
	{
		$("#passwordlength").html("");
	}
	
	if(password2.length < 8 || password2.length > 24 || password != password2)
	{
		$("#alertpassword").html("<% multilang(LANG_WARNING_UNMATCHED_PASSWORD); %>");
		$("#alertpassword").attr("color","red");
		return false;
	}
	else{

		$("#alertpassword").html("");
		$("#alertpassword").attr("color","black");
		return true;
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
	$("#XForm").attr("action", "/boaform/admin/formPasswordSetup");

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
<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_MENU_ADMIN_USER); %>", "id_user_manage");</script>
<div id="x_id_user_manage" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_MENU_ADMIN_USER); %></div>
<div class="x_form_area">

<div id="password_erro_div" style="display:none ">
<font id="password_erro"></font>
</div>

<div id="check_old_password">
	<ul id="cur_username" class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_LOGIN_ID); %>：</li>
		<li class="x_form_input">
			<select name="username" id="username" style="width:170px" value=0 onClick='if_ValueChange()'>
				 <% ShowAccountList(); %>
			</select>
		</li>	
	</ul>
	<ul id="old_password" class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_OLD_PASSWORD); %>：</li>
		<li class="x_form_input">
			<input name="oldPasswd" id="oldPasswd" type="password" autocomplete="off" value="" style="width:160px" maxlength="30" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" />
		</li>
	</ul>
</div>
	<ul id="line_newUserName" class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NEW_USERNAME); %>：</li>
		<li class="x_form_input">
			<input name="newUserName" id="newUserName" type="text" value="" style="width:160px" maxlength="30"/>
			<font id="alertnewUserName"><font>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NEW_PASSWORD); %>：</li>
		<li class="x_form_input">
			<input name="newPasswd" id="newPasswd" type="password" value="" style="width:160px" maxlength="30" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" />
			<font id="passwordlength"><font>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CONFIRM_NEW_PASSWORD); %>：</li>
		<li class="x_form_input">
			<input name="affirmPasswd" id="affirmPasswd" type="password" value="" style="width:160px" maxlength="30" onkeypress="return OnKeyPress(event, X_INPUT_PASSWD);" />
			<font id="alertpassword" color="#FF0000"><font>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_LOGIN_EXPIRE_TIME); %>：</li>
		<li class="x_form_input">
			<input name="logoutTime" id="logoutTime" type="text" value="" style="width:160px" maxlength="30"/>
			<font id="alertlogoutTime" color="#FF0000"><font>
		</li>
	</ul>
	<div id="div_Accountlist" name="div_Accountlist">				
	<table id="Accountlist" class="x_table" style="color:#333333;">
	<tbody>
		<tr>
		<th><% multilang(LANG_LOGIN_ID); %></th>
		<th><% multilang(LANG_PERMISSIONS); %></th>
		<th><% multilang(LANG_LOGIN_EXPIRE_TIME); %></th>
		</tr>
		<tr disabled="true">
		<td>CMCCAdmin</td>
		<td><% multilang(LANG_MANAGE_MAINTAIN_ACCOUNT); %></td>
		<td>300</td>
		</tr>
	</tbody>
	</table>
	</div>	

</div>

</div>

<div id="div_save" class="x_form_save">
	<input type="button" id="btn_new" name="btn_new" class="btn_save" value="<% multilang(LANG_ADD); %>" />
	<input type="button" id="btn_save" name="btn_save" class="btn_save" value="<% multilang(LANG_MODIFY); %>"/>
	<input type="button" id="btn_delete" name="btn_delete" class="btn_save" value="<% multilang(LANG_DELETE); %>"/>
	<input type="hidden" id="action" name="action" value="">
	<input type="hidden" name="submit-url" value="/user.asp">
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


