<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$replace = str_replace(?, 'b', ?);

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$replace = (fn($search, $subject) => str_replace($search, 'b', $subject));

?>
