<template>
  <main class="home">
    <!--Top Nav Bar-->
    <nav class="topnav">
      <img src="./img/HomeSafetyLogo" alt="Home Safety System Logo" />
    </nav>

    <!--Header-->
    <header class="header">
      <h2 id="MyHome-text">My <b>Home</b></h2>
    </header>

    <!--Alarm Control Section-->
    <section class="alarm-control">
      <div class="alarm-header">
        <img class="icon" src="./img/alarm_bell" alt="bell icon" />
        <h2>Alarm Control</h2>
      </div>

      <div class="armed-box">
        <p id="armed">ARMED</p>
        <ul>
          <li>Red LED ON</li>
          <li>Motion Sensor ON</li>
          <li>Flame Sensor ON</li>
          <li>Sound Sensor ON</li>
        </ul>
      </div>
      <div class="disarmed-box">
        <p id="disarmed">DISARM</p>
        <ul>
          <li>Green LED ON</li>
          <li>Motion Sensor OFF</li>
          <li>Flame Sensor OFF</li>
          <li>Sound Sensor OFF</li>
        </ul>
      </div>
    </section>

    <!--First row of sensors-->
    <div class="sensors-row">
      <div class="box">
        <div class="box-header">
          <img class="icon" src="" />
          <h3>Motion Detection</h3>
        </div>
      </div>

      <div class="box">
        <div class="box-header">
          <img class="icon" src="" />
          <h3>Locks</h3>
        </div>
      </div>

      <div class="box">
        <div class="box-header">
          <img class="icon" src="" />
          <h3>Smoke Detector</h3>
        </div>
      </div>
    </div>

    <!--Second row of sensors-->
    <div class="sensors-row">
      <div class="box-second">
        <div class="box-header">
          <img class="icon" src="" />
          <h3>Temperature</h3>
        </div>
      </div>

      <div class="box-second">
        <div class="box-header">
          <img class="icon" src="" />
          <h3>Humidity</h3>
        </div>
      </div>
    </div>

    <section class="activity">
      <h3>Activity</h3>
      <!-- EMPTY container, can add real time values later -->
    </section>
  </main>
</template>

<style scoped></style>
