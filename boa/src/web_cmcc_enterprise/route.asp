<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">
.button_save {
	background: #36bdd2 none repeat scroll 0 0;
	border: 1px solid #36bdd2;
	border-radius: 4px;
	color: white;
	cursor: pointer;
	font-size: 14px;
	height: 30px;
}
</style>

<script type="text/javascript">

<% initProductInfo(); %>

</script>

<script type="text/javascript">
Ont.CurMainMenu = "network";
Ont.CurSubMenu  = "route";

function WebInit()
{
	route_web_init();
	$("#routeform4_add").click(function() {
		IPModeSelected(4);
	});
	$("#routeform6_add").click(function() {
		IPModeSelected(6);
	});
	$("#rip_add_disp").click(function() {
		ripIpModeSelected(4);
	});
	$("#ripng_add_disp").click(function() {
		ripIpModeSelected(6);
	});
	

	$("#rip_add").click(function() {
		ripform.rip_addName.value="addRipRule";
		$("#ripform").submit();
	});
	$("#ripng_add").click(function() {
		ripngform.ripng_addName.value="addRipngRule";
		$("#ripngform").submit();
	});
	$("#rip_del").click(function() {
		$("#riptableform").submit();
	});
	$("#ripng_del").click(function() {
		$("#ripngtableform").submit();
	});
	$("#route_add4_submit").click(function() {
		var v4AddResult = addClick();
		if(v4AddResult){
			route_add4.routeform4_Modifyaddname.value="addRule";
			$("#route_add4").submit();
		}
	});
	$("#routeform4_del").click(function() {
		routeform4.routeform4_Modifydelname.value="DelRule";
		$("#routeform4").submit();
	});
	$("#route_add6_submit").click(function() {
		var v6AddResult = addClickv6();
		if(v6AddResult){
			route_add6.route_add6_Name.value="addV6Rule";
			$("#route_add6").submit();
		}
	});
	$("#routeform6_del").click(function() {
		routeform6.routeform6_delName.value="delV6Rule";
		$("#routeform6").submit();
	});
	
}


function route_web_init()
{
	var wannum = 0;
	IPModeSelected(0)
	ripIpModeSelected(0);
}

function ripIpModeSelected(ver)
{
	if (ver == 0) {
		$("#ipv4_rip").hide();
		$("#ipv6_rip").hide();
	}
	else if (ver == 4) {
		$("#ipv4_rip").show();
		$("#ipv6_rip").hide();
	}
	else {
		$("#ipv4_rip").hide();
		$("#ipv6_rip").show();
	}
	RecalcHelpHeight();
}

function IPModeSelected(ver) 
{
	if (ver == 0) {
		$("#ipv4_route").hide();
		$("#ipv6_route").hide();
	}
	else if (ver == 4) {
		$("#ipv4_route").show();
		//$("#ipv4_table").show();
		$("#ipv6_route").hide();
		//$("#ipv6_table").hide();
	}
	else {
		$("#ipv4_route").hide();
		//$("#ipv4_table").hide();
		$("#ipv6_route").show();
		//$("#ipv6_table").show();
	}
	RecalcHelpHeight();
}

//]]>
</script>

<script type="text/javascript">
var ifnum;

function selected()
{
	document.rip.ripDel.disabled = false;
}

function resetClicked()
{
	document.rip.ripDel.disabled = true;
}

function disableDelButton()
{
  if (verifyBrowser() != "ns") {
	disableButton(document.rip.ripDel);
	disableButton(document.rip.ripCancel);
  }
}
function authTypeChange()
{
	with ( document.forms[1] ) 
	{
		if ((auth_type.value == 2) || (auth_type.value == 3))
		{
			key.disabled = false;
		}
		else
		{
			key.disabled = true;
		}
	}
}
function versionChange()
{
	with ( document.forms[1] ) 
	{
		receive_mode.value = mode.value;
		send_mode.value = mode.value;
		if (((receive_mode.value == 0) || (receive_mode.value == 1)) &&
			((send_mode.value == 0) || (send_mode.value == 1)))
		{
			auth_type.selectedIndex = 0;
			auth_type.disabled = true;
			key.disabled = true;
		}
		else
		{
			auth_type.disabled = false;
			key.disabled = false;
		}
	}

	authTypeChange();
}
function on_submit()
{
	with ( document.forms[0] ) 
	{
		receive_mode.value = mode.value;
		send_mode.value = mode.value;
		if ((auth_type.value == 2) || (auth_type.value == 3))
		{
			if (key.value == "")
			{
				alert("<% multilang(LANG_NO_KEY_SPECIFIED_STR);%>!");
				return false;
			}
		}
	}

	return true;
}
function rip_del_click(idx)
{
	$("#rip_del").val(idx);
	$("#riptableform").submit();
	return;
}
function ripng_del_click(idx)
{
	$("#ripng_del").val(idx);
	$("#ripngtableform").submit();
	return;
}
function postGW( enable, destNet, subMask, nextHop, metric, interface, select )
{
	//document.route.enable.checked = enable;
	document.route.destNet.value=destNet;
	document.route.subMask.value=subMask;
	document.route.nextHop.value=nextHop;
	//document.route.metric.value=metric;
	document.route.interface.value=interface;	
	document.route.select_id.value=select;	
}

function checkDest(ip, mask)
{
	var i, dip, dmask, nip;

	for (i=1; i<=4; i++) {
		dip = getDigit(ip.value, i);
		dmask = getDigit(mask.value,  i);
		nip = dip & dmask;
		if (nip != dip)
			return true;
	}
	return false;
}

function addClick()
{
	if ( document.route.destNet.value == "0.0.0.0") {
		alert("<% multilang(LANG_INVALID_DESTINATION_VALUE);%>");
		return false;
	}
	if ( document.route.subMask.value == "0.0.0.0") {
		alert("<% multilang(LANG_INVALID_SUBNET_MASK_VALUE);%>");
		return false;
	}	
	if (checkDest(document.route.destNet, document.route.subMask) == true) {
		alert("<% multilang(LANG_DESTINATION_IP_ADDRESS_STR);%> "+ document.route.destNet.value + " <% multilang(LANG_SUBNET_MASK);%> " + document.route.subMask.value + " <% multilang(LANG_MISMATCH_ST);%>。");
		document.route.subMask.focus();
		return false;
	}
	if (!checkHostIP(document.route.destNet, 1))
		return false;
	if (!checkNetmask(document.route.subMask, 1))
		return false;
	if (document.route.interface.value==65535) {
		if (document.route.nextHop.value=="" ) {
			alert("<% multilang(LANG_ADDRESS_CANNOT_BE_EMPTY_STR);%>!");
			document.route.nextHop.focus();
			return false;
		}

		if (!checkHostIP(document.route.nextHop, 0))
			return false;
	}
	
	if(document.route.nextHopEnable.value==0 && document.route.intfEnable.value==0) {
		alert("<% multilang(LANG_NEED_TO_ENABLE_THE_USE_OF_THE_GATEWAY_IP_ADDRESS_OR_THE_USE_OF_THE_INTERFACE_STR);%>");
		return false;
	}
	
	return true;
}
function postGWv6( enable, destNet, prefixLen, nextHop, interface, select )
{
	document.routev6.enable.checked = enable;
	document.routev6.destNet.value=destNet;
	document.routev6.prefixLen.value=prefixLen;
	document.routev6.nextHop.value=nextHop;
	document.routev6.interface.value=interface;	
	document.routev6.select_id.value=select;	
}

function addClickv6()
{
    //check destination
	if ( validateKeyV6IP( document.routev6.destNet.value ) == 0 ) {
           if(! validateKeyV6Prefix( document.routev6.destNet.value) )
           {
				alert("<% multilang(LANG_DESTNET_IS_NOT_VALID_IPV6_NET);%>!");
				document.routev6.destNet.focus();
				return false;
		   }
	}
    else if (! isGlobalIpv6Address( document.routev6.destNet.value) )
	{
		alert("<% multilang(LANG_DESTNET_IS_NOT_VALID_IPV6_HOST);%>!");
		document.routev6.destNet.focus();
		return false;
	}

	if (( document.routev6.prefixLen.value == '')
	|| (!isNumber(document.routev6.prefixLen.value))
	|| (parseInt(document.routev6.prefixLen.value) > 128)
	|| (parseInt(document.routev6.prefixLen.value) < 0))
	{
		alert("<% multilang(LANG_PREFIX_LENGTH_ERROR_STR);%>");
		document.routev6.prefixLen.focus();
		return false;
	}

    //check Next Hop
	if(document.routev6.nextHopEnable.checked==true)
	{
		if (document.routev6.nextHop.value=="" ) {
			alert("<% multilang(LANG_ENTER_NEXT_HOP_IP_OR_SELECT_A_GW_INTERFACE);%>!");
			document.routev6.nextHop.focus();
			return false;
		}

		if ( validateKeyV6IP( document.routev6.nextHop.value ) == 0 ) {
			alert("<% multilang(LANG_INVALID_NEXT_HOP_VALUE);%>");
			document.routev6.nextHop.focus();
			return false;
		}
		else
		{
			if (! isUnicastIpv6Address( document.routev6.nextHop.value) ){
				alert("<% multilang(LANG_NEXTHOP_IS_NOT_VALID_GLOBAL_AND_UNICAST_IPV6_ADDRESS);%>!");
				document.routev6.nextHop.focus();
				return false;
			}
		}
	}
	//changeListMenu(0);
	return true;
}
function routeClick(url)
{
	var wide=600;
	var high=400;
	if (document.all)
		var xMax = screen.width, yMax = screen.height;
	else if (document.layers)
		var xMax = window.outerWidth, yMax = window.outerHeight;
	else
	   var xMax = 640, yMax=480;
	var xOffset = (xMax - wide)/2;
	var yOffset = (yMax - high)/3;

	var settings = 'width='+wide+',height='+high+',screenX='+xOffset+',screenY='+yOffset+',top='+yOffset+',left='+xOffset+', resizable=yes, toolbar=no,location=no,directories=no,status=no,menubar=no,scrollbars=yes';

	window.open( url, 'RouteTbl', settings );
}

function backMain()
{
	window.location.href='/route.asp';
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
	
	$("#rip_cancel").click(function() {
		onCancel();
	});
	$("#ripng_cancel").click(function() {
		onCancel();
	});
	$("#route_add4_cancel").click(function() {
		onCancel();
	});
	$("#routeform4_cancel").click(function() {
		onCancel();
	});
	$("#route_add6_cancel").click(function() {
		onCancel();
	});
	$("#routeform6_cancel").click(function() {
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
function on_submit(act)
{
	with (document.forms[0]) {
		action.value = act;
		submit();
	}
}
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
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_DYNAMIC_ROUTING_STR);%>", "dhcp_route");</script>

<div id="x_dhcp_route" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_ROUTING_RIP_CONFIGURATION_STR);%></div>
<div class="x_form_area">
<!-- RIP table -->
<form id="riptableform" action="/boaform/formRip" method=POST name="rip_table">
	<script type="text/javascript">WriteDynamicTable("IPV4 <% multilang(LANG_RIP_ROUTE_LIST_STR);%>", "RIPRouteTableContainer");</script>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<% showRipIf(); %>
	</table>
	<div id="dyn_save" class="x_form_save">
	<input type="hidden" id="rip_del" class="btn_save" value="<% multilang(LANG_DELETE);%>" name="ripDel"/>
	<input type="button" id="rip_add_disp" class="btn_cancel" value="<% multilang(LANG_ADD);%>" name="ripAddDisp" />
	<input type="button" id="rip_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL);%>" name="ripCancel" />
	<input type="hidden" name="submit-url" value="/route.asp">
	<script>
		<% checkWrite("ripNum"); %>
	</script>
	</div>
</form>

<div id="ipv4_rip" name="ipv4_rip">
<form id="ripform" action="/boaform/formRip" method=POST name="rip">
	<ul class="x_form_line" >
		<li class="x_form_caption"><% multilang(LANG_ENABLE_RIP_CONFIGURATION_STR);%>：</li>
		<li class="x_form_input">
			<input type="radio" value="0" name="rip_on" <% checkWrite("rip-on-0"); %> ><% multilang(LANG_ELINK_DISABLE);%>&nbsp;&nbsp;
			<input type="radio" value="1" name="rip_on" <% checkWrite("rip-on-1"); %> ><% multilang(LANG_ELINK_ENABLE);%>&nbsp;&nbsp;
			<input class="button_save" type="submit" value="<% multilang(LANG_ELINK_SAVE);%>/<% multilang(LANG_APPLY_CHANGES);%>" name="ripSet">
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();" >
		<li class="x_form_caption"><% multilang(LANG_WAN_LIST);%>：</li>
		<li class="x_form_input">
			<select name="rip_if" style="width:114px">
				<option value="65535">br0</option>
				<%  if_wan_list("rt_enterprise");  %>
			</select>
		</li>
		<li class="x_form_caption"><% multilang(LANG_VERSION);%>: </li>
		<li class="x_form_input">
			<select id="mode" name="mode" style="width:114px" onChange="versionChange()">
				<option value="0" selected="selected">None</option>
				<option value="1">RIP1</option>
				<option value="2">RIP2</option>
				<option value="3">Both</option>
			</select>
		</li>
		<div style="display:none">
		<li class="x_form_caption"><% multilang(LANG_RECEIVE_VERSION_STR);%>: </li>
		<li class="x_form_input">
			<select id="receive_mode" name="receive_mode" style="width:114px" onChange="versionChange()">
				<option value="0" selected="selected">None</option>
				<option value="1">RIP1</option>
				<option value="2">RIP2</option>
				<option value="3">Both</option>
			</select>
		</li>
		<li class="x_form_caption"><% multilang(LANG_TRANSFER_VERSION_STR);%>: </li>
		<li class="x_form_input">
			<select id="send_mode" name="send_mode" onChange="versionChange()">
				<option value="0" selected="selected">None</option>
				<option value="1">RIP1</option>
				<option value="2">RIP2</option>
				<option value="3">RIP1COMPAT</option>
			</select>
		</li>
		</div>
		<li class="x_form_caption"><% multilang(LANG_VERIFICATION_METHOD_STR);%>:</li>
		<li class="x_form_input">
			<select id="auth_type" name="auth_type" onChange="authTypeChange()">
			<option value="0">None</option>
			<option value="2">text</option>
			<option value="3">md5</option>
			</select>
		</li>
		<li class="x_form_caption"><% multilang(LANG_KEY_STR);%>:</li>
		<li class="x_form_input">
			<input id="key" name="key" type="text" maxlength="32" style="width:103px">
			<input class="btn_save" type="button" id="rip_add" value="<% multilang(LANG_ADD);%>" name="ripAdd" onClick='on_submit();'>
			<input class="btn_save" type="hidden" id="rip_addName" name="ripAddName" value="">
		</li>

	</ul>
	<div id="sta_save" class="x_form_save">
		<input type="hidden" name="submit-url" value="/route.asp">
	</div>
</form>
</div>
<br><br><br><br><br><br>
<!--IPv6 rip -->
<form id="ripngtableform" action="/boaform/formRipng" method=POST name="ripng_table">
	<script type="text/javascript">WriteDynamicTable("IPV6 <% multilang(LANG_RIP_ROUTE_LIST_STR);%>", "RIPV6RouteTableContainer");</script>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<% showRipngIf(); %>
	</table>
	<div id="dyn_save" class="x_form_save">
	<input type="hidden" id="ripng_del" class="btn_save" value="删除<% multilang(LANG_DELETE);%>" name="ripngDel"/>
	<input type="button" id="ripng_add_disp" class="btn_cancel" value="<% multilang(LANG_ADD);%>" name="ripngAddDisp" />
	<input type="button" id="ripng_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL);%>" name="ripngCancel" />
	<input type="hidden" name="submit-url" value="/route.asp">
	<script>
		<!-- <% checkWrite("ripngNum"); %> -->
	</script>
	</div>
</form>
<div id="ipv6_rip" name="ipv6_rip">
<form id="ripngform" action="/boaform/formRipng" method=POST name="ripng">
	<ul class="x_form_line" >
		<li class="x_form_caption"><% multilang(LANG_ENABLE_RIPNG_CONFIGURATION_STR);%>：</li>
		<li class="x_form_input">
			<input type="radio" value="0" name="ripng_on" <% checkWrite("ripng-on-0"); %> ><% multilang(LANG_ELINK_DISABLE);%>&nbsp;&nbsp;
			<input type="radio" value="1" name="ripng_on" <% checkWrite("ripng-on-1"); %> ><% multilang(LANG_ELINK_ENABLE);%>&nbsp;&nbsp;
			<input class="button_save" type="submit" value="<% multilang(LANG_ELINK_SAVE);%>/<% multilang(LANG_APPLY_CHANGES);%>" name="ripngSet">
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();" >
		<li class="x_form_caption"><% multilang(LANG_WAN_LIST);%>：</li>
		<li class="x_form_input">
			<select name="ripng_if" style="width:114px">
				<option value="65535">br0</option>
				<%  if_wan_list("ripng");  %>
			</select>
		</li>
		<li class="x_form_caption"><% multilang(LANG_VERSION);%>: </li>
		<li class="x_form_input">
			<select id="ripngmode" name="ripngmode" style="width:114px">
				<option value="5" selected="selected">ripng</option>
			</select>
			<input class="btn_save" type="button" id="ripng_add" value="<% multilang(LANG_ADD);%>" name="ripngAdd" onClick='on_submit();'>
			<input class="btn_save" type="hidden" id="ripng_addName" value="" name="ripngAddName">
		</li>
	</ul>
	<div id="sta_save" class="x_form_save">
		<input type="hidden" name="submit-url" value="/route.asp">
	</div>
</form>
</div>
</div>
</div>

<!-- ****************************************************************************** -->

<!--static route -->
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_STATIC_ROUTE);%>", "static_route");</script>
<div id="x_static_route" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_STATIC_ROUTE);%></div>

<div class="x_form_area">
<div style="display:none">
<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_CHOOSE_AGREEMENT_TYPE_STR);%>');" onmouseout="$H();" >
	<li class="x_form_caption">IP <% multilang(LANG_PROTOCOL_STR);%>：</li>
	<li class="x_form_input">
		<select id="ipver" name="ipver">
			<option value="4">IPv4</option>
			<option value="6">IPv6</option>
		</select>
	</li>
</ul>
</div>
<div id="ipv4_table" name="ipv4_table">
<!--route table -->
<form id="routeform4" action="/boaform/formRouting" method=POST name="tablev4">
	<script type="text/javascript">WriteDynamicTable("IPv4 <% multilang(LANG_STATIC_ROUTE);%>", "IPv4StaticRouteTableContainer");</script>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<% showStaticRoute(); %>
	</table>
	<div id="sta_save" class="x_form_save">
		<input type="button" id="routeform4_add" class="btn_save" name="addRoute4" value="<% multilang(LANG_ADD);%>" />
		<input type="button" id="routeform4_del" class="btn_save" name="delRoute" value="<% multilang(LANG_DELETE);%>"  />
		<input type="hidden" id="routeform4_Modifydelname" name="delV4Routename" value="">
		<input type="button" id="routeform4_cancel" class="btn_cancel"  value="<% multilang(LANG_CANCEL);%>" />
		<input type="hidden" name="submit-url" value="/route.asp">
	</div>
</form>
</div>

<div id="ipv4_route" name="ipv4_route">
<form id="route_add4" action="/boaform/formRouting" method=POST name="route">
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_SET_THE_DESTINATION_IP_ADDRESS_OR_NETWORK_SEGMENT_STR);%>');" onmouseout="$H();" >
		<li class="x_form_caption"><% multilang(LANG_DESTINATION_IP_ADDRESS_STR);%>：</li>
		<li class="x_form_input">
     	<input type='text' name="destNet" maxlength="15" size="20" onkeypress="return OnKeyPress(event, X_INPUT_IP);" />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_SET_THE_DESTINATION_IP_ADDRESS_OR_NETWORK_SEGMENT_STR);%>');" onmouseout="$H();" >
		<li class="x_form_caption"><% multilang(LANG_DESTINATION_SUBNET_MASK_STR);%>：</li>
		<li class="x_form_input">
     	<input type='text' name="subMask" maxlength="15" size="20" onkeypress="return OnKeyPress(event, X_INPUT_IP);"/>
		</li>
	</ul>
	<div id='wanIf'>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();" >
			<li class="x_form_caption">
				<input type="checkbox" name="intfEnable" value=0 onChange="checkChange(this)">IPV4 <% multilang(LANG_INTERFACE);%>：
			</li>
			<li class="x_form_input">
				<select name="interface" style="width: 166px;">
					<%  if_wan_list("rtv4");%>
				</select>
			</li>
		</ul>
	</div>
	<input type="hidden" value="" name="select_id">
           
	<div id='nexthop'>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();" >
			<li class="x_form_caption">
			<input type="checkbox" name="nextHopEnable" value=0 onChange="checkChange(this)"><% multilang(LANG_GATEWAY_ADDRESS_STR);%>：
			</li>
			<li class="x_form_input">
				<input type='text' name="nextHop" onkeypress="return OnKeyPress(event, X_INPUT_IP);" />
			</li>
		</ul>
	</div>
	<div id="sta_save" class="x_form_save">
		<input type="button" id="route_add4_submit" class="btn_save" name="addRoute" value="<% multilang(LANG_CONFIRM);%>" />
		<input type="hidden" id="routeform4_Modifyaddname" name="addV4Routename" value="">
		<input type="button" id="route_add4_cancel" class="btn_cancel"  name="cancelRoute"  value="<% multilang(LANG_CANCEL);%>" />
		<input type="hidden" name="submit-url" value="/route.asp">
	</div>
</form>
</div>

<!--IPV6 static toute -->
<div id="ipv6_table" name="ipv6_table">
<form id="routeform6" action="/boaform/formIPv6Routing" method=POST name="tablev6">
	<script type="text/javascript">WriteDynamicTable("IPv6 <% multilang(LANG_STATIC_ROUTE);%>", "IPv6StaticRouteTableContainer");</script>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
	  <% showIPv6StaticRoute(); %>
	</table>
	<div id="sta_save" class="x_form_save">
		<input type="button" id="routeform6_add" class="btn_save" name="addRoute6" value="<% multilang(LANG_ADD);%>" />
		<input type="button" id="routeform6_del" class="btn_save" value="<% multilang(LANG_DELETE);%>" name="delV6Route">
		<input type="hidden" id="routeform6_delName" class="btn_save" value="" name="delV6RouteName">
		<input type="button" id="routeform6_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL);%>" />
		<input type="hidden" value="/route.asp" name="submit-url">
		&nbsp;&nbsp;
	</div>
</form>
</div>
<div id="ipv6_route" name="ipv6_route">
<form id="route_add6" action="/boaform/formIPv6Routing" method=POST name="routev6">
  <ul class="x_form_line">
      <li class="x_form_caption"><% multilang(LANG_STATIC_ROUTE);%>:</li>
      <li class="x_form_input"><input type="checkbox" name="enable" value="1" checked><% multilang(LANG_MAC_MAP_ENABLE);%></li>
  </ul>
  <ul class="x_form_line">
      <li class="x_form_caption"><% multilang(LANG_DESTINATION_NETWORK_ADDRESS_STR);%>:</li>
      <li class="x_form_input"><input type="text" name="destNet" size="40" maxlength="64"></li>
  </ul>
  <ul class="x_form_line">
      <li class="x_form_caption"><% multilang(LANG_VOIP_PREFIX_LENGTH);%>:</li>
      <li class="x_form_input"><input type="text" name="prefixLen" size="40" maxlength="64"></li>
  </ul>
  <ul class="x_form_line">
      <li class="x_form_caption"><input type="checkbox" name="nextHopEnable" value=0 onChange="checkChange(this)"><% multilang(LANG_DEFAULT_GATEWAY_STR);%></li>
      <li class="x_form_input"><input type="text" name="nextHop" size="40" maxlength="64"></li>
  </ul>
  <ul class="x_form_line">
      <li class="x_form_caption"><% multilang(LANG_USE_INTERFACE_STR);%>:</li>
      <li class="x_form_input"><select name="interface">
          <%  if_wan_list("rtv6");%>
      	</select></li>
  </ul>
  <input type="hidden" value="" name="select_id">

	<div id="sta_save" class="x_form_save">
		<input class="btn_save"  type="button" value="<% multilang(LANG_CONFIRM);%>" id="route_add6_submit" name="addV6Route">&nbsp;&nbsp;
		<input class="btn_save"  type="hidden" value="" id="route_add6_Name" name="addV6RouteName">
		<input class="btn_cancel"  type="button" value="<% multilang(LANG_CANCEL);%>" id="route_add6_cancel" name="delV6Route">&nbsp;&nbsp;
		<input type="hidden" name="intfEnable" value="1">
		<input type="hidden" value="/route.asp" name="submit-url">
	</div>
</form>
</div>
</div>


<div style="clear:both;"></div>

<!-- end of div[content] -->

</div>

</div>

</body>
</html>


