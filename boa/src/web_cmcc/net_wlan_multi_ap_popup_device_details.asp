<%@LANGUAGE="VBSCRIPT" CODEPAGE="65001"%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>中国移动-WLAN配置</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js"></script>
<SCRIPT language="javascript" type="text/javascript">
var count;
var nbTableHtmlString = "";
var staTableHtmlString = "";
var lanTableHtmlString = "";
var is_ctcapd_support = <% checkWrite("is_ctcapd_support"); %>;

function loadInfo() {
    // var urlParams = new URLSearchParams(window.location.search);
    // count = urlParams.get('count');
    var results = new RegExp('[\?&]' + 'count' + '=([^&#]*)').exec(window.location.href);
    count = decodeURI(results[1]) || 0;

	var string_json = '<% checkWrite("topology_json_string"); %>';
	var object_json = JSON.parse(string_json);

    var curr_device = get_device_json(object_json);
    var rssi;

    nbTableHtmlString += '<tr class="hdb"><td>MAC Address</td><td>Name</td><td>RSSI</td><td>Connected Band</td></tr>';
    staTableHtmlString += '<tr class="hdb"><td >MAC Address</td><td>RSSI</td><td>Connected Band</td><td>Downlink</td><td>Uplink</td></tr>';
	lanTableHtmlString += '<tr class="hdb"><td >MAC Address</td></tr>';

    if (0 != curr_device["neighbor_devices"].length) {
        for (nb in curr_device["neighbor_devices"]) {
            nbTableHtmlString += '<tr class="tbl_body"><td>';
            nbTableHtmlString += curr_device["neighbor_devices"][nb].neighbor_mac;
            nbTableHtmlString += '</td><td>';
            nbTableHtmlString += curr_device["neighbor_devices"][nb].neighbor_name;
            nbTableHtmlString += '</td><td>';
            if(is_ctcapd_support)
            {
            	if (parseInt(curr_device["neighbor_devices"][nb].neighbor_rssi) != -1) {
	                rssi = 100 - parseInt(curr_device["neighbor_devices"][nb].neighbor_rssi);
	                nbTableHtmlString += '-';
	                nbTableHtmlString += rssi.toString();
            	} else {
					nbTableHtmlString += 'N/A';
				}
            }
            else
                nbTableHtmlString += curr_device["neighbor_devices"][nb].neighbor_rssi;
            nbTableHtmlString += '</td><td>';
            nbTableHtmlString += curr_device["neighbor_devices"][nb].neighbor_band;
            nbTableHtmlString += '</td></tr>';

        }
    }

    if (0 != curr_device["station_info"].length) {
        for (nb in curr_device["station_info"]) {

            staTableHtmlString += '<tr class="tbl_body"><td>';
            staTableHtmlString += curr_device["station_info"][nb].station_mac;
            staTableHtmlString += '</td><td>';
            if(is_ctcapd_support)
            {
                if (parseInt(curr_device["station_info"][nb].station_rssi) != -1) {
					rssi = 100 - parseInt(curr_device["station_info"][nb].station_rssi);
	                staTableHtmlString += '-';
	                staTableHtmlString += rssi.toString();
                } else {
					staTableHtmlString += 'N/A';
				}
            }
            else
                staTableHtmlString += curr_device["station_info"][nb].station_rssi;
            staTableHtmlString += '</td><td>';
            staTableHtmlString += curr_device["station_info"][nb].station_connected_band;
            staTableHtmlString += '</td><td>';
            staTableHtmlString += curr_device["station_info"][nb].station_downlink;
            staTableHtmlString += '</td><td>';
            staTableHtmlString += curr_device["station_info"][nb].station_uplink;
            staTableHtmlString += '</td></tr>';

        }
    }

	if (0 != curr_device["lan_port_info"].length) {
        for (nb in curr_device["lan_port_info"]) {
            lanTableHtmlString += '<tr><td>';
            lanTableHtmlString += curr_device["lan_port_info"][nb].Non_1905_neighbour_mac_address;
            lanTableHtmlString += '</td></tr>';
        }
    }

    document.getElementById("nbTableContainer").innerHTML = nbTableHtmlString;
	document.getElementById("staTableContainer").innerHTML = staTableHtmlString;
	document.getElementById("lanTableContainer").innerHTML = lanTableHtmlString;
}

var device_counter = 0;

function get_device_json(object_json) {
    device_counter++;
    if (device_counter == count) {
        return object_json;
    }
	// htmlString += '<li>';
	// htmlString += object_json.device_name + ' | ' + object_json.mac_address + ' | <input type="button" value="Show Details" onClick="showDetailOnClick(' + device_counter.toString() + ')">';
	if (0 != object_json["child_devices"].length) {
		for (child_device in object_json["child_devices"]) {
            var return_object = get_device_json(object_json["child_devices"][child_device]);
            if (0 == return_object) {
                continue;
            } else {
                return return_object;
            }
		}
    }

    return 0;
}

</SCRIPT>

</head>

<body onload="loadInfo();">
<blockquote>
<div style="padding-left:5px; padding-top:5px">
<div align="left"><b>WLAN Easy Mesh Device Details</b></div>
<table>
  <tr><td>
 This table shows the details of individual EasyMesh device in the network, child neighbor list and associated station list.
  </td></tr>
  <tr><td><hr size=1 noshade align=top></td></tr>
</table>

<table>
  <tr>
		<td width="100%" colspan=2><b>Neighbor RSSI (excluding parent AP):</b></td>
  </tr>
</table>

<form action=/boafrm/formWirelessTbl method=POST name="formWirelessTbl">
<table class="flat" border="1" cellpadding="1" cellspacing="1" width="100%" id='nbTableContainer'>


<!-- <tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>Agent1</td><td><font size=2>120</td></tr>
<tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>EasyMesh_Agent</td><td><font size=2>120</td></tr> -->
<!-- <td width="60"><font size=2><b>Rx Packet</b></td>
<td width="60"><font size=2><b>Tx Rate (Mbps)</b></td>
<td width="60"><font size=2><b>Power Saving</b></td>
<td width="60"><font size=2><b>Expired Time (s)</b></td></tr> -->
</table>

<table>
  <tr>
		<td width="100%" colspan=2><b>Station Info:</b></td>
  </tr>
</table>

<table class="flat" border="1" cellpadding="1" cellspacing="1" width="100%" id='staTableContainer'>
<!--
<td width="250"><font size=2><b>SSID</b></td>
-->
<!-- <td width="60"><font size=2><b>Mode</b></td> -->

<!-- <tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>120</td><td><font size=2>5G</td><td><font size=2>100</td><td><font size=2>50</td></tr>
<tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>120</td><td><font size=2>5G</td><td><font size=2>100</td><td><font size=2>50</td></tr>
<tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>120</td><td><font size=2>5G</td><td><font size=2>100</td><td><font size=2>50</td></tr> -->
<!-- <td width="60"><font size=2><b>Expired Time (s)</b></td></tr> -->

</table>

<table>
  <tr>
		<td width="100%" colspan=2><b>LAN Station Info:</b></td>
  </tr>
</table>

<table class="flat" border="1" cellpadding="1" cellspacing="1" width="100%" id='lanTableContainer'>
<!--
<td width="250"><font size=2><b>SSID</b></td>
-->
<!-- <td width="60"><font size=2><b>Mode</b></td> -->

<!-- <tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>120</td><td><font size=2>5G</td><td><font size=2>100</td><td><font size=2>50</td></tr>
<tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>120</td><td><font size=2>5G</td><td><font size=2>100</td><td><font size=2>50</td></tr>
<tr class="tbl_body"><td><font size=2>f0:25:b7:ce:57:36</td><td><font size=2>120</td><td><font size=2>5G</td><td><font size=2>100</td><td><font size=2>50</td></tr> -->
<!-- <td width="60"><font size=2><b>Expired Time (s)</b></td></tr> -->

</table>

<table>
  <tr><td>
  <input type="hidden" value="/wlstatbl.htm" name="submit-url">
  <input type="button" value="更新" class="link_bg" onclick="location.reload(true);">&nbsp;&nbsp;
  <input type="button" value="关闭" class="link_bg" name="close" onClick="javascript: window.close();">
  </tr></td>
</table>
</form>
</div>
</blockquote>
</body>

</html>
