<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$subject = 'a';
$replace = str_replace($subject, 'b', ?);

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$subject = 'a';
$replace = (fn($subject2) => str_replace($subject, 'b', $subject2));

?>
