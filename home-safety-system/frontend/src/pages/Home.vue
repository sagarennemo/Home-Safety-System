<template>
  <main class="home">
    <nav class="topnav">
      <img src="./img/HomeSafetyLogo" alt="Home Safety System Logo" />
    </nav>
    <header class="header">
      <h2 id="MyHome-text">My <b>Home</b></h2>
    </header>
    <section class="Alarm-Control">
      <div>
        <img src="./img/alarm_bell" alt="bell icon" />
        <h2>Alarm Control</h2>
      </div>

      <div class="armed">
        <p id="armed">ARMED</p>
        <ul>
          <li>Red LED ON</li>
          <li>Motion Sensor ON</li>
          <li>Flame Sensor ON</li>
          <li>Sound Sensor ON</li>
        </ul>
      </div>
      <div class="disarmed">
        <p id="disarmed">DISARM</p>
        <ul>
          <li>Green LED ON</li>
          <li>Motion Sensor OFF</li>
          <li>Flame Sensor OFF</li>
          <li>Sound Sensor OFF</li>
        </ul>
      </div>
    </section>
    <div class="sensors-first-container">
      <div class="box">
        <div class="box-header">
          <img src="" />
          <h3>Motion Detection</h3>
        </div>
      </div>
      <div class="box">
        <div class="box-header">
          <img src="" />
          <h3>Locks</h3>
        </div>
      </div>
      <div class="box">
        <div class="box-header">
          <img src="" />
          <h3>Smoke Detector</h3>
        </div>
      </div>
    </div>
    <div class="sensors-second-container">
      <div class="box-second">
        <div class="box-header">
          <img src="" />
          <h3>Temperature</h3>
        </div>
      </div>
      <div class="box-second">
        <div class="box-header">
          <img src="" />
          <h3>Humidity</h3>
        </div>
      </div>
    </div>
    <section class="activity"></section>
  </main>
</template>
<style></style>
