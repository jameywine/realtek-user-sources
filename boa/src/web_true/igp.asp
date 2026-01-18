<% SendWebHeadStr();%>
<title>IGP <% multilang(LANG_CONFIGURATION); %></title>

<SCRIPT>
var igp_choise;
var bgp_as;
var bgp_routerId;
var isis_area;
var isis_level;
function showIgpWeb()
{
	document.formIgp.igp_method.value=igp_choise;
	document.formIgp.as.value=bgp_as;
	document.formIgp.router_id.value=bgp_routerId;
	document.formIgp.area.value=isis_area;
	document.formIgp.level.value=isis_level;
	showigpsetting();
}
function on_submit(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

function deleteClick(obj)
{
	if ( !confirm('<% multilang(LANG_CONFIRM_DELETE_ONE_ENTRY); %>') ) {
		return false;
	}
	else{
		obj.isclick = 1;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		return true;
	}
}
function checkigp(obj)
{
	if(document.formIgp.igp_method.value == 2)
	{
		if (!checkHostIP(document.formIgp.ospfIP, 1))
			return false;
		if (!checkNetmask(document.formIgp.ospfMask, 1))
			return false;
	}
	else if(document.formIgp.igp_method.value == 3)
	{
		if(document.formIgp.as.value<0 ||document.formIgp.as.value>65535)
		{
			alert("invalid as!");
			return false;
		}
		if (!checkHostIP(document.formIgp.router_id, 1))
			return false;
		if(document.formIgp.neighbour.value=="" && document.formIgp.bgpIpAddr.value=="")
		{
			alert("cannot be empty!");
			return false;
		}
		if(document.formIgp.neighbour.value!="") 
		{
			if(!checkHostIP(document.formIgp.neighbour, 1))
				return false;
			if(document.formIgp.remoteAs.value<0 || document.formIgp.remoteAs.value>65535)
			{
				alert("invalid remoteAs!");
				return false;
			}
		}
		if(document.formIgp.bgpIpAddr.value!="") 
		{
			if(!checkHostIP(document.formIgp.bgpIpAddr, 1))
				return false;
			if(!checkNetmask(document.formIgp.bgpMask, 1))
				return false;
		}
	}
	else if(document.formIgp.igp_method.value == 4)
	{
		if(document.formIgp.area.value<0 || document.formIgp.area.value>255)
		{
			alert("invalid area!");
			return false;
		}
	}
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
function submitarguments(obj)
{
	if(document.formIgp.igp_method.value == 3)
	{
		if(document.formIgp.as.value<0 ||document.formIgp.as.value>65535)
		{
			alert("invalid as!");
			return false;
		}
		if (!checkHostIP(document.formIgp.router_id, 1))
			return false;
	}
	else if(document.formIgp.igp_method.value == 4)
	{
		if(document.formIgp.area.value<0 || document.formIgp.area.value>255)
		{
			alert("invalid area!");
			return false;
		}
	}
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
function showigpsetting()
{	
	var igpselection = get_by_id("igp_method");
	var form1 = document.formIgp ;
	
	get_by_id("RIP_setting").style.display = "none";	
	get_by_id("OSPF_setting").style.display = "none";
	get_by_id("BGP_setting").style.display = "none";
	get_by_id("ISIS_setting").style.display = "none";
	
	if ( igpselection.value == 1)                 /* RIP */
	{	
		get_by_id("RIP_setting").style.display = "";
	}
	else if ( igpselection.value == 2 )            /*OSPF*/
	{
		get_by_id("OSPF_setting").style.display = "";
	}
	else if ( igpselection.value == 3 )             /*BGP*/
	{
		get_by_id("BGP_setting").style.display = "";
	}
	else if ( igpselection.value == 4 )          /* ISIS */
	{
		get_by_id("ISIS_setting").style.display = "";
	}
	else 
		;
}
function OnChooseDeviceType(obj)
{
 var bgpMode = document.getElementById("bgpMode").value;
 if(bgpMode == "0")
 {
   document.getElementById("bgpMode_neighbour1").style.display = '';
   document.getElementById("bgpMode_neighbour2").style.display = '';
   document.getElementById("bgpMode_neighbour3").style.display = '';
   document.getElementById("bgpMode_neighbour4").style.display = '';
   document.getElementById("bgpMode_network1").style.display = 'none';
   document.getElementById("bgpMode_network2").style.display = 'none';
   document.getElementById("bgpMode_network3").style.display = 'none';
   document.getElementById("bgpMode_network4").style.display = 'none';

 }
 if(bgpMode == "1")
 {
   document.getElementById("bgpMode_neighbour1").style.display ='none';
   document.getElementById("bgpMode_neighbour2").style.display ='none';
   document.getElementById("bgpMode_neighbour3").style.display ='none';
   document.getElementById("bgpMode_neighbour4").style.display ='none';
   document.getElementById("bgpMode_network1").style.display = '';
   document.getElementById("bgpMode_network2").style.display = '';
   document.getElementById("bgpMode_network3").style.display = '';
   document.getElementById("bgpMode_network4").style.display = '';
 }
}
function deleteAllClick(obj)
{
	if ( !confirm('Do you really want to delete the all entries?') ) {
		return false;
	}
	else{
		obj.isclick = 1;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		return true;
	}
}
</SCRIPT>
</head>

<body>
<div class="intro_main ">
	<p class="intro_title">IGP <% multilang(LANG_CONFIGURATION); %></p>
	<p class="intro_content"><% multilang(LANG_IGP_DESCRIBE); %></p>
</div>

<form action=/boaform/formIGP method=POST name="formIgp">
<div class="data_common data_common_notitle">
	<table>
		<tr>
		<th width="30%"><% multilang(LANG_IGP); %> <% multilang(LANG_PROTOCOL); %>:</th>
		<td width="70%">
			<select size="1" id="igp_method" name="igp_method" onChange="showigpsetting();">
				<option value="0">NONE</option>
				<option value="1">RIP</option>
				<option value="2">OSPF</option>
				<option value="3">BGP</option>
				<option value="4">ISIS</option>
			</select>
		</td>
		<td><input class="inner_btn" type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="apply_igp_method" onClick="return on_submit(this)"></td>
	</table>
</div>
<div id="RIP_setting" style="display:none">
	<div class="data_common data_common_notitle">
		<table> 
			<tr>
				<th width="30%"><% multilang(LANG_INTERFACE); %>:</th>
				<td>
					<select name="rip_if">
					<option value="65535">br0</option>
					<% if_wan_list("rt"); %>
					</select>
				</td>
			</tr>
			
			<tr>
				<th width="30%"><% multilang(LANG_RECEIVE_MODE); %>:</th>
				<td>
					<select size="1" name="receive_mode">
					<option value="0"><% multilang(LANG_NONE); %></option>
					<option value="1">RIP1</option>
					<option value="2">RIP2</option>
					<option value="3"><% multilang(LANG_BOTH); %></option>
					</select>
				</td>
			</tr>
			
			<tr>
				<th width="30%"><% multilang(LANG_SEND_MODE); %>:</th>
				<td>
					<select size="1" name="send_mode">
					<option value="0"><% multilang(LANG_NONE); %></option>
					<option value="1">RIP1</option>
					<option value="2">RIP2</option>
					<option value="4">RIP1COMPAT</option>
				</select>
				</td>
			</tr>
		</table>
	</div>
	<div class="btn_ctl">	
		<input type="submit" value="<% multilang(LANG_ADD); %>" name="ripAdd" class="link_bg" onClick="return checkigp(this)"></td>
	</div>

	<div class="column">
		<div class="column_title">
			<div class="column_title_left"></div>
				<p><% multilang(LANG_RIP_CONFIG_TABLE); %></p>
			<div class="column_title_right"></div>
		</div>
		<div class="data_common data_vertical">
			<table>
				<% showRipIf(); %>
			</table>
		</div>
	</div>
	<div class="btn_ctl">
		<input type="submit" value="<% multilang(LANG_DELETE_SELECTED); %>" name="ripDel" onClick="return deleteClick(this)" class="link_bg">&nbsp;&nbsp;  
		<input type="submit" value="<% multilang(LANG_DELETE_ALL); %>" name="ripDelAll" onClick="return deleteAllClick(this)" class="link_bg">&nbsp;&nbsp;&nbsp;
	</div>
</div>

<div id="OSPF_setting" style="display:none">
	<div class="data_common data_common_notitle">
		<table>
			<tr>
				<th width="30%"><%multilang(LANG_IP_ADDRESS);%>:</th>
				<td><font size=2><input type="text" name="ospfIP" id="ospfIP" size="10" maxlength="15"></td>
			</tr>
			<tr>
				<th width="30%"><%multilang(LANG_SUBNET_MASK);%>:</th>
				<td><font size=2><input type="text" name="ospfMask" id="ospfMask" size="10" maxlength="15"></td>
			</tr>
		</table>
	</div>
	<div class="btn_ctl">	
		<input type="submit" value="<% multilang(LANG_ADD); %>" name="ospfAdd" class="link_bg" onClick="return checkigp(this)"></td>
	</div>
	<div class="column">
		<div class="column_title">
			<div class="column_title_left"></div>
				<p><% multilang(LANG_OSPF_CONFIG_TABLE); %></p>
			<div class="column_title_right"></div>
		</div>
		<div class="data_common data_vertical">
			<table>
				<% showOspfIf(); %>
			</table>
		</div>
	</div>
	<div class="btn_ctl">
		<input type="submit" value="<% multilang(LANG_DELETE_SELECTED); %>" name="ospfDel" onClick="return deleteClick(this)" class="link_bg">&nbsp;&nbsp;  
		<input type="submit" value="<% multilang(LANG_DELETE_ALL); %>" name="ospfDelAll" onClick="return deleteAllClick(this)" class="link_bg">&nbsp;&nbsp;&nbsp;
	</div>
</div>

<div id="BGP_setting" style="display:none" >
	<div class="column">
		<div class="data_common data_common_notitle">
			<table  id="BGP_setting_table" > 
				<tr>
					<th width="30%"><%multilang(LANG_AS);%>:</th>
					<td ><font size=2><input type="text" name="as" id="as" size="10" maxlength="15"></td>
				</tr>
				<tr>
					<th width="30%"><%multilang(LANG_ROUTER_ID);%>:</th>
					<td ><font size=2><input type="text" name="router_id" id="router_id" size="10" maxlength="15"></td>
					
				</tr>
				<tr >
					<td colspan=4 bgcolor=#ddeeff> <input type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="applyBgp" class="inner_btn" onClick="return submitarguments(this)"></td>
				</tr>
				</table>
				<table >
			            <tbody><tr >
			              <td width="20%" class="table1_right"><select name="bgpMode" id="bgpMode" onchange="OnChooseDeviceType(this);">
					  <option value="0"><%multilang(LANG_NEIGHBOUR);%></option>
			                  <option value="1"><%multilang(LANG_NETWORK);%></option>
			                </select></td>
			                 <th name="bgpMode_neighbour1" id="bgpMode_neighbour1" width="15%"><%multilang(LANG_IP_ADDRESS);%>:</th>
				         <td name="bgpMode_neighbour2" id="bgpMode_neighbour2" width="25%"><font size=2><input type="text" name="neighbour" id="neighbour" size="10" maxlength="15"></td>
				         <th name="bgpMode_neighbour3" id="bgpMode_neighbour3" width="15%"><%multilang(LANG_REMOTE_AS);%>:</th>
				         <td name="bgpMode_neighbour4" id="bgpMode_neighbour4" width="25%"><font size=2><input type="text" name="remoteAs" id="remoteAs" size="10" maxlength="15"></td>
				         <th name="bgpMode_network1" id="bgpMode_network1" width="15%" style="display:none"><%multilang(LANG_IP_ADDRESS);%>:</th>
				         <td name="bgpMode_network2" id="bgpMode_network2" width="25%" style="display:none"><font size=2><input type="text" name="bgpIpAddr" id="bgpIpAddr" size="10" maxlength="15"></td>
				         <th name="bgpMode_network3" id="bgpMode_network3" width="15%" style="display:none"><%multilang(LANG_MASK);%>:</th>
				         <td name="bgpMode_network4" id="bgpMode_network4" width="25%" style="display:none"><font size=2><input type="text" name="bgpMask" id="bgpMask" size="10" maxlength="15"></td>
			            </tr>
			          </tbody></table>
		</div>
	</div>
	<div class="btn_ctl">	
		<input type="submit" value="<% multilang(LANG_ADD); %>" name="bgpAdd" class="link_bg" onClick="return checkigp(this)"></td>
	</div>
	<div class="column">
		<div class="column_title">
			<div class="column_title_left"></div>
				<p><% multilang(LANG_BGP_NEIGHBOUR_CONFIG_TABLE); %></p>
			<div class="column_title_right"></div>
		</div>
		<div class="data_common data_vertical">
			<table>
				<% showBgpNeighbourIf(); %>                                             
			</table>
		</div>
	</div>
	<div class="btn_ctl">
		<input type="submit" value="<% multilang(LANG_DELETE_SELECTED); %>" name="bgpDelNeighbour" onClick="return deleteClick(this)" class="link_bg">&nbsp;&nbsp;  
		<input type="submit" value="<% multilang(LANG_DELETE_ALL); %>" name="bgpDelAllNeighbour" onClick="return deleteAllClick(this)" class="link_bg">&nbsp;&nbsp;&nbsp;
	</div>
	<div class="column">
		<div class="column_title">
			<div class="column_title_left"></div>
				<p><% multilang(LANG_BGP_NETWORK_CONFIG_TABLE); %></p>
			<div class="column_title_right"></div>
		</div>
		<div class="data_common data_vertical">
			<table>
				<% showBgpNetworkIf(); %>                                             
			</table>
		</div>
	</div>
	<div class="btn_ctl">
		<input type="submit" value="<% multilang(LANG_DELETE_SELECTED); %>" name="bgpDelNetwork" onClick="return deleteClick(this)" class="link_bg">&nbsp;&nbsp;  
		<input type="submit" value="<% multilang(LANG_DELETE_ALL); %>" name="bgpDelAllNetwork" onClick="return deleteAllClick(this)" class="link_bg">&nbsp;&nbsp;&nbsp;
	</div>
</div>

<div id="ISIS_setting" style="display:none" >
	<div class="column">
		<div class="data_common data_common_notitle">
			<table  id="ISIS_setting_table" > 
				<tr>
					<th width="30%"><%multilang(LANG_AREA);%>:</th>
					<td width="70%"><font size=2><input type="text" name="area" id="area" size="10" maxlength="15"></td>
				</tr>
				<tr>
					<th width="30%"><%multilang(LANG_LEVEL);%>:</th>
					<td>
						<select size="1" name="level">
							<option value="1"><%multilang(LANG_LEVEL);%>-1</option>
							<option value="2"><%multilang(LANG_LEVEL);%>-1-2</option>
							<option value="3"><%multilang(LANG_LEVEL);%>-2</option>
						</select>
					</td>
				</tr>
				<tr >
					<td colspan=4 bgcolor=#ddeeff> <input type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="applyIsis" class="inner_btn" onClick="return submitarguments(this)"></td>
				</tr>
				<tr>
					<th width="30%"><% multilang(LANG_INTERFACE); %>:</th>
						<td>
							<select name="isis_if">
							<option value="65535">br0</option>
							<% if_wan_list("rt"); %>
							</select>
						</td>
				</tr>
			</table>
		</div>
	</div>
	<div class="btn_ctl">	
		<input type="submit" value="<% multilang(LANG_ADD); %>" name="isisAdd" class="link_bg" onClick="return checkigp(this)"></td>
	</div>
	
	<div class="column">
		<div class="column_title">
			<div class="column_title_left"></div>
				<p><% multilang(LANG_ISIS_CONFIG_TABLE); %></p>
			<div class="column_title_right"></div>
		</div>
		<div class="data_common data_vertical">
			<table>
				<% showIsisIf(); %>                                            
			</table>
		</div>
	</div>
	<div class="btn_ctl">
		<input type="submit" value="<% multilang(LANG_DELETE_SELECTED); %>" name="isisDel" onClick="return deleteClick(this)" class="link_bg">&nbsp;&nbsp;  
		<input type="submit" value="<% multilang(LANG_DELETE_ALL); %>" name="isisDelAll" onClick="return deleteAllClick(this)" class="link_bg">&nbsp;&nbsp;&nbsp;
	</div>
</div>
	<input type="hidden" value="/igp.asp" name="submit-url">
	<input type="hidden" name="postSecurityFlag" value="">
	<script>
		<% initPage("igp_init");  %>
		showIgpWeb(); 
	</script>
</form>
<br><br>
</body>

</html>

